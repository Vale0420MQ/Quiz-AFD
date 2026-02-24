# afd.py
import sys

def es_mayus(c): return 'A' <= c <= 'Z'
def es_minus(c): return 'a' <= c <= 'z'
def es_digito(c): return '0' <= c <= '9'
def es_espacio(c): return c in (' ', '\t', '\n', '\r')

def analizar(texto: str):
    i = 0
    n = len(texto)
    tokens = []

    while i < n:
        # Estado START: saltar espacios
        while i < n and es_espacio(texto[i]):
            i += 1
        if i >= n:
            break

        c = texto[i]

        # Transición: START -> PLUS
        if c == '+':
            # mirar si es ++
            if i + 1 < n and texto[i + 1] == '+':
                tokens.append(("INCR", "++"))
                i += 2
            else:
                tokens.append(("SUMA", "+"))
                i += 1

            # Validación simple: después de + o ++ no puede venir minúscula/dígito pegado
            if i < n and (es_minus(texto[i]) or es_digito(texto[i])):
                return None  # NO ACEPTA
            continue

        # Transición: START -> ID
        if es_mayus(c):
            j = i + 1
            while j < n and (es_minus(texto[j]) or es_digito(texto[j])):
                j += 1

            # Si el siguiente char es "raro" (no espacio, no '+', no mayúscula, no EOF) => NO ACEPTA
            if j < n:
                nxt = texto[j]
                if not (es_espacio(nxt) or nxt == '+' or es_mayus(nxt)):
                    return None

            lexema = texto[i:j]
            tokens.append(("ID", lexema))
            i = j
            continue

        # Cualquier otro símbolo no permitido
        return None

    return tokens

def main():
    if len(sys.argv) != 2:
        print("Uso: python afd_tokens.py archivo.txt")
        sys.exit(1)

    ruta = sys.argv[1]
    try:
        with open(ruta, "r", encoding="utf-8") as f:
            texto = f.read()
    except OSError:
        print("NO ACEPTA")
        sys.exit(0)

    tokens = analizar(texto)
    if tokens is None:
        print("NO ACEPTA")
        return

    for tipo, lex in tokens:
        if tipo == "ID":
            print(f"ID {lex}")
        else:
            print(tipo)

if __name__ == "__main__":
    main()