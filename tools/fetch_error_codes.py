"""Save KingSong's list of error codes and their texts, which its app downloads.

Usage: python3 tools/fetch_error_codes.py [--login] [output file, default app/error-codes.json]
The server refuses this without a login (tried 2026-12-25), so --login asks for your own KingSong account in the terminal.
The password goes only to KingSong's server, encrypted, and is not saved or shown.
The file is replaced only if the server returned a list.
"""
import getpass, json, os, pathlib, sys
from fetch_firmware import ask

DEFAULT = pathlib.Path(__file__).resolve().parent.parent / 'app/error-codes.json'


# Log in with the account typed in, and return the ID of the session. The request name is the newer app's (1.4.173). Its field names
# could not be read there, so they are those of 1.3.9. The server understands them: it answers that an unknown account does not exist
def login():
    if not sys.stdin.isatty(): raise ValueError('--login must be run in a terminal, so that the password can be typed in unseen')
    account = input('KingSong account: ')
    d = ask('staff/staffLogin', sid=None, account=account, password=getpass.getpass('Password (not shown): '))
    if not isinstance(d, dict) or not d.get('sid'): raise ValueError('staff/staffLogin: the answer has no session ID')
    return str(d['sid'])


# Get the list first, then replace the saved file in one go
def main():
    args = sys.argv[1:]
    own = '--login' in args
    if own: args.remove('--login')
    if len(args) > 1 or any(a.startswith('-') for a in args): sys.exit(__doc__)
    dst = pathlib.Path(args[0]) if args else DEFAULT
    try:
        codes = ask('equipment/troublecode', **({'sid': login()} if own else {}))
    except (OSError, ValueError) as e:
        sys.exit(f'{e}\n{dst} was not changed')
    tmp = dst.with_name(dst.name + '.tmp')
    tmp.write_text(json.dumps(codes, ensure_ascii=False, indent=1), encoding='utf-8')
    os.replace(tmp, dst)
    print(f'{len(codes)} codes saved in {dst}')


if __name__ == '__main__':
    main()
