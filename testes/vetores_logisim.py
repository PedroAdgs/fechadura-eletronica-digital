"""Compara a tabela do Logisim com os resultados esperados do contrato."""

from itertools import product, zip_longest
from pathlib import Path
from sys import argv


def expected_rows():
    yield ("ID[4] CONF[4] THRESH[4] PAR VALID_SCAN BTN_EXIT DOOR_CLOSED TAMPER "
           "DIFF[4] CARRY ID_OK E_PAR AUTH UNLOCK ALARM PAR_ERR USER_N[8] SEG[7]")
    digits = (126, 48, 109, 121, 51, 91, 31, 112, 127, 115)
    for i, c, threshold in product(range(16), repeat=3):
        for par, valid, button, door, tamp in product(range(2), repeat=5):
            error = (i.bit_count() + par) % 2
            allowed = 1 <= i <= 7
            carry = c >= threshold
            auth = bool(valid and not error and allowed and carry)
            minterm = 8 * auth + 4 * button + 2 * door + tamp
            unlock = minterm in (6, 10, 14)
            alarm = minterm in (0, 1, 3, 5, 7, 9, 11, 13, 15)
            user = 255 - (1 << i) if auth else 255
            seg = digits[i] if valid and i < len(digits) else 0
            yield (f"{i:04b} {c:04b} {threshold:04b} {par} {valid} {button} {door} {tamp} "
                  f"{(c-threshold)%16:04b} {int(carry)} {int(allowed)} {error} {int(auth)} "
                  f"{int(unlock)} {int(alarm)} {valid and error} {user:08b} {seg:07b}")


def check(path):
    with path.open(encoding="utf-8") as stream:
        for index, (observed, expected) in enumerate(zip_longest(stream, expected_rows())):
            if observed is None or expected is None:
                raise SystemExit(f"Contagem divergente na linha {index+1}")
            columns = observed.split()
            if index:
                if len(columns) == 20:
                    # O modo binário do Logisim imprime blocos de até quatro bits.
                    columns = columns[:16] + [columns[16] + columns[17], columns[18] + columns[19]]
                columns = [
                    f"{int(value, 16):0{width}b}" if value.startswith("0x") else value
                    for value, width in zip(columns, (4, 4, 4, *([1] * 5), 4, *([1] * 7), 8, 7),
                                             strict=True)
                ]
            if columns != expected.split():
                raise SystemExit(f"Linha {index+1} diverge.\nEsperado {expected}\nObtido   {observed}")
    if index != 131072:
        raise SystemExit(f"Contagem inesperada: {index}")
    print(f"Logisim: {index} vetores verificados")


if __name__ == "__main__":
    if len(argv) == 1:
        print("\n".join(expected_rows()))
    else:
        check(Path(argv[1]))
