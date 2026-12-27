// Requests whose answers can come late or out of order, such as a file that is fetched or a change that the worker takes or
// refuses: each gets a number, and only the answer to the newest one counts. Apart from the page so that it can be tested.

export class Newest {
  #last = 0
  // A new request is made: its number. Every earlier one is old from here on
  next() { return ++this.#last }
  // Whether this is the number of the last request
  is(number) { return number === this.#last }
}

// What the worker's answer to a change of rider means for the page: 'on', this rider is on the wheel (also if another was
// chosen since: that answer is still to come); 'back', the list goes back to the rider on the wheel; or 'old', a refusal of
// a rider who is no longer the one chosen: nothing to do. asked: the Newest that numbered the changes
export const answered = ({ done, number }, asked) => done ? 'on' : asked.is(number) ? 'back' : 'old'
