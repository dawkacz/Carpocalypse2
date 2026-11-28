"""Hash a Carmageddon 1/2 typed cheat the way KevKeyService does.

Letters are the game's key index plus one (A=22 ... Z=47, 0=12 ... 9=21).
Prints code:code2 in the form CheckKevKeys compares.
"""
import sys

MASK = 0xFFFFFFFF


def key_code(ch):
    if "a" <= ch <= "z":
        return 22 + (ord(ch) - ord("a"))
    if "0" <= ch <= "9":
        return 12 + (ord(ch) - ord("0"))
    if ch == " ":
        return 107
    if ch == "-":
        return 49
    raise SystemExit("no key code for %r" % ch)


def hash_cheat(text):
    total = code = code2 = 0
    for ch in text.lower():
        key = key_code(ch)
        total = (total + key) & MASK
        code = (code + (key << 11)) & MASK
        code = ((code >> 17) + (code << 4)) & MASK
        code2 = ((code2 >> 29) + key * key + (code2 << 3)) & MASK
    return ((code >> 11) + (total << 21)) & MASK, code2


def main(argv):
    if len(argv) < 2:
        raise SystemExit("usage: hash_cheat.py CODE [CODE ...]")
    for text in argv[1:]:
        code, code2 = hash_cheat(text)
        print("%08x:%08x %s" % (code, code2, text))


if __name__ == "__main__":
    main(sys.argv)
