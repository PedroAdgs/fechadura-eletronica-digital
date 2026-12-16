"""Compara a tabela do Logisim com os resultados esperados do contrato."""

from itertools import chain, product


def expected_rows():
    yield ("ID[12] CONF[4] THRESH[4] PAR VALID_SCAN BTN_EXIT DOOR_CLOSED TAMPER "
           "DIFF[4] CARRY ID_OK E_PAR AUTH UNLOCK ALARM PAR_ERR USER_N[8] SEG[7]")
    digits = (126, 48, 109, 121, 51, 91, 31, 112, 127, 115)
    # Varia todos os IDs, as duas síndromes e os cinco sinais de controle.
    id_cases = product(range(4096), (8, 9), (9,), range(32))
    # Varia os 256 pares CONF/THRESH, mantendo IDs de fronteira.
    score_cases = product((0, 1, 7, 8, 9, 10, 16, 2048, 4095), range(16), range(16), (2, 10))
    for i, c, threshold, flags in chain(id_cases, score_cases):
        par, valid, button, door, tamp = (flags >> bit & 1 for bit in range(5))
        error = (i.bit_count() + par) % 2
        allowed = i != 0
        carry = c >= threshold
        auth = bool(valid and not error and allowed and carry)
        minterm = 8 * auth + 4 * button + 2 * door + tamp
        unlock = minterm in (6, 10, 14)
        alarm = minterm in (0, 1, 3, 5, 7, 9, 11, 13, 15)
        user = 255 - (1 << i) if auth and i < 8 else 255
        seg = digits[i] if valid and i < len(digits) else 0
        yield (f"0x{i:03x} 0x{c:x} 0x{threshold:x} {par} {valid} {button} {door} {tamp} "
               f"0x{(c-threshold)%16:x} {int(carry)} {int(allowed)} {error} {int(auth)} "
               f"{int(unlock)} {int(alarm)} {valid and error} 0x{user:02x} 0x{seg:02x}")


if __name__ == "__main__":
    for row in expected_rows():
        print(row)
