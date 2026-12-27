// Which controller program a ride starts with: one of the list that this copy of the project offers, or a file chosen by
// hand. The page's list of versions holds both, so what is selected there is always what the next ride gets.

export const OWN = 'own'                             // the value in that list of the file chosen by hand

export class Programs {
  #own = null; #read

  // read(file): the bytes of a file of the list
  constructor(read) { this.#read = read }

  // A file was chosen by hand and can be run: it is kept for every ride that asks for it. Returns what it is called
  keep(file, firmware) { this.#own = { name: file.replace(/(-decrypted)?\.bin$/, ''), firmware }; return this.#own.name }

  // The program of a choice { value, label }: { name, firmware }, or null if there is none
  async get(choice) {
    if (!choice) return null
    return choice.value === OWN ? this.#own : { name: choice.label, firmware: await this.#read(choice.value) }
  }
}
