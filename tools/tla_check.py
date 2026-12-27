#!/usr/bin/env python3
"""Check the TLA+ models in tla/ with TLC, and compare what holds and what fails with what is written here.

    tools/tla_check.py                     every model and property
    tools/tla_check.py Ride Swap           only these models
    tools/tla_check.py --trace Ride LoopWhileChipRuns
                                           print TLC's shortest example for one property that fails (as the code is)
    tools/tla_check.py --trace Ride LoopWhileChipRuns --fixed
                                           the same with the model's repair switched on

Each model has the code's behaviour as it is (Fix = FALSE) and, where a repair is modelled, with it (Fix = TRUE).
A property marked 'fails' is a fault that TLC finds: the check passes while TLC still finds it, and tells you when it
no longer does, so that the table and docs/state-machines.md are brought up to date with a repair.

Needs Java and tla2tools.jar in .tools/tla/ (docs/tools.md, "TLA+ models"). Exit code 0: all as expected; 1: not; 3: no TLC.
"""
import argparse, concurrent.futures, pathlib, re, shutil, subprocess, sys, tempfile

R = pathlib.Path(__file__).resolve().parent.parent
JAR = R / '.tools/tla/tla2tools.jar'

# Each model: its constants as the code is, and its properties: (name, 'invariant' or 'property', verdict as the code
# is, verdict with the repair or None if the model has no repair for it). A 'property' is a temporal one (liveness)
MODELS = {
    'Ride': ({'MaxMessages': '4'}, [
        ('TypeOK', 'invariant', 'holds', 'holds'),
        ('OneLoop', 'invariant', 'holds', 'holds'),
        ('WaitsOnlyPaused', 'invariant', 'holds', 'holds'),
        ('FollowsThePage', 'invariant', 'holds', 'holds'),
        ('LoopWhileChipRuns', 'invariant', 'fails', 'holds'),
        ('BusyEnds', 'property', 'fails', 'holds')]),
    'Swap': ({'Riders': '{"a", "b", "c"}', 'MaxChanges': '3'}, [
        ('PageKnowsTheRider', 'invariant', 'holds', 'holds'),
        ('ListShowsTheRider', 'invariant', 'fails', 'holds')]),
    'Keys': ({'Keys': '{"p", "up"}', 'Power': '"p"'}, [
        ('MarkIsLevel', 'invariant', 'holds', 'holds'),
        ('NothingStuck', 'invariant', 'fails', 'holds')]),
    'Remote': ({'Values': '{"a", "b"}', 'MaxSets': '3'}, [
        ('PageKnows', 'invariant', 'holds', 'holds'),
        ('RefusedMeansNotTaken', 'invariant', 'fails', 'holds')]),
    'Choices': ({'Files': '{"a", "b"}', 'MaxChoices': '3'}, [
        ('RunsThePickedProgram', 'invariant', 'fails', 'holds'),
        ('SaysWhatRuns', 'invariant', 'fails', 'holds')]),
    'VerifyLock': ({'Firsts': '{"main"}', 'Others': '{"b1", "b2"}', 'MaxEdits': '1'}, [
        ('OneAtATime', 'invariant', 'holds', 'holds'),
        ('HeldByTheLiving', 'invariant', 'holds', 'holds'),
        ('AllEnd', 'property', 'holds', 'holds'),
        ('RememberedWasRun', 'invariant', 'fails', 'holds'),
        ('MainGoesFirst', 'invariant', 'fails', None)]),
    'Hold': ({'RiderChanges': 'TRUE'}, [
        ('CableOnlyOnTheStand', 'invariant', 'holds', None),
        ('OnePlace', 'invariant', 'holds', None),
        ('RiderWhereOneCanBe', 'invariant', 'holds', None),
        ('Consistent', 'invariant', 'holds', None),
        ('RaisingHandHolds', 'invariant', 'fails', None),
        ('NoRideWithoutItsRider', 'invariant', 'fails', None),
        ('NothingHoldsARider', 'invariant', 'fails', None)]),
}
NO_FIX = {'Hold'}                                     # models without a Fix constant


# The Java to run TLC with: the one in .tools, else the one on the path
def java():
    for found in sorted(R.glob('.tools/jdk-*/Contents/Home/bin/java')) + sorted(R.glob('.tools/jdk-*/bin/java')): return str(found)
    return shutil.which('java')


# Run TLC on one property of one model. Returns ('holds' or 'fails' or 'error', TLC's output)
def tlc(model, prop, kind, fixed):
    constants = dict(MODELS[model][0])
    if model not in NO_FIX: constants['Fix'] = 'TRUE' if fixed else 'FALSE'
    with tempfile.TemporaryDirectory() as t:
        shutil.copy(R / 'tla' / f'{model}.tla', t)       # TLC looks for the configuration beside the model
        # each TLC gets its own temporary folder: it unpacks its standard modules there, and two at once got in each other's way
        (pathlib.Path(t) / f'{model}.cfg').write_text('SPECIFICATION Spec\n' + ''.join(f'CONSTANT {k} = {v}\n' for k, v in constants.items())
                          + f'{"INVARIANT" if kind == "invariant" else "PROPERTY"} {prop}\n')
        r = subprocess.run([java(), '-XX:+UseParallelGC', f'-Djava.io.tmpdir={t}', '-cp', str(JAR), 'tlc2.TLC', '-deadlock', '-workers', '2', '-metadir', t, f'{model}.tla'],
                           capture_output=True, text=True, cwd=t)
    out = r.stdout + r.stderr
    if 'No error has been found' in out: return 'holds', out
    if re.search(r'Invariant \w+ is violated|Temporal properties were violated', out): return 'fails', out
    return 'error', out


# TLC's example as short lines: the first state whole, then only what changed in each next one
def trace(out):
    states = re.findall(r'^State (\d+): <?(.*?)>?\n(.*?)(?=\n\n|\nState |\Z)', out, re.S | re.M)
    lines, last = [], {}
    for number, action, body in states:
        now = dict(re.findall(r'^/\\ (\w+) = (.*?)(?=\n/\\ |\Z)', body, re.S | re.M))
        now = {k: ' '.join(v.split()) for k, v in now.items()}
        diff = {k: v for k, v in now.items() if last.get(k) != v}
        what = re.sub(r' line.*', '', action) or 'Initial state'
        lines.append(f'{number:>3}. {what}: ' + (', '.join(f'{k} = {v}' for k, v in diff.items()) if diff else '(the same state: it stays here for ever)'))
        last = now
    if 'Back to state' in out: lines.append('     ' + re.search(r'Back to state.*', out).group(0).split(':')[0] + ': and so on for ever')
    return lines


def main():
    a = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    a.add_argument('names', nargs='*'); a.add_argument('--trace', action='store_true'); a.add_argument('--fixed', action='store_true')
    args = a.parse_args()
    if not JAR.exists() or not java():
        print('TLC is not here: put tla2tools.jar in .tools/tla/ (docs/tools.md, "TLA+ models"). Nothing was checked.'); return 3
    if args.trace:
        if len(args.names) != 2: a.error('--trace takes a model and one of its properties')
        model, prop = args.names
        kind = next(k for n, k, *_ in MODELS[model][1] if n == prop)
        verdict, out = tlc(model, prop, kind, args.fixed)
        print(f'{model}.{prop}{" with the repair" if args.fixed else ""}: {verdict}')
        print('\n'.join(trace(out)) if verdict == 'fails' else out if verdict == 'error' else '')
        return 0
    unknown = [n for n in args.names if n not in MODELS]
    if unknown: a.error(f'no such model: {unknown[0]}. There are: {", ".join(MODELS)}')
    jobs = [(m, p, k, fixed, want) for m, (_, props) in MODELS.items() if not args.names or m in args.names
            for p, k, now, mended in props for fixed, want in ((False, now), (True, mended)) if want]
    with concurrent.futures.ThreadPoolExecutor(4) as pool:
        got = list(pool.map(lambda j: tlc(*j[:4]), jobs))
    bad = 0
    for (m, p, k, fixed, want), (verdict, out) in zip(jobs, got):
        ok = verdict == want; bad += not ok
        print(f'{"ok" if ok else "DIFFERS":8}{m}.{p}{" (with the repair)" if fixed else ""}: {verdict}' + ('' if ok else f', expected: {want}'))
        if verdict == 'error': print('        ' + '\n        '.join(out.strip().split('\n')[-12:]))
    print(f'\n{len(jobs) - bad} of {len(jobs)} as expected.' + (' A fault that TLC no longer finds was repaired: bring MODELS here and docs/state-machines.md up to date.' if bad else ''))
    return 1 if bad else 0


if __name__ == '__main__': sys.exit(main())
