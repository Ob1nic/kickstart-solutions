
t = int(input())

for caso in range(1, t + 1):
    n = input()

    soma = sum(int(d) for d in n)
    digito = (9 - soma % 9) % 9

    resultado = ""
    inseriu = False

    for d in n:
        if not inseriu and int(d) > digito:
            if resultado or digito != 0:
                resultado += str(digito)
                inseriu = True

        resultado += d

    if not inseriu:
        resultado += str(digito)

    print(f"Case #{caso}: {resultado}")