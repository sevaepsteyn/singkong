// What the card of a battery shows under its numbers: what KingSong's controller program does with only one of the two in the wheel.
// From docs/controller/reference.md, "Riding on one battery"; a test holds the figures against that page.
export const ALONE = [
  'In the simulator all 20 controller versions start on one battery and ride on it, also when the other one is taken out on the way.',
  'They only warn: 27, a battery does not answer, some 34 to 37 s after the pack falls silent (21 to 24 s in 2.37 and 2.38), as error 27 on the display at a standstill and voice message 10. No tilt-back and no lower speed limit came with it, at the factory\'s 20 km/h limit.',
  'The warning stays: it was still on 100 s after the pack was put back (2.55). The program stops asking a silent pack after some 24 s, and did not ask it again within the minute tried.',
  'Not tried on a wheel. With one battery there is nothing left if that one switches off.',
]

// home: the document that makes the elements
export function alone(home) {
  const add = (parent, name, text) => { const element = home.createElement(name); element.textContent = text; parent.append(element); return element }
  const root = home.createElement('div'); root.className = 'voices'
  add(root, 'h3', 'Riding on one battery')
  for (const text of ALONE) add(root, 'p', text)
  return root
}
