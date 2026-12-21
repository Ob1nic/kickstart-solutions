
# Google Kick Start 2022 - Round A

## Challenge Nine

**Linguagem:** Python 3

**Objetivo:** Inserir exatamente um dígito em um número inteiro positivo, formando o menor número possível que seja múltiplo de 9, sem zeros à esquerda.

---

## 1. Entendendo o problema

Recebi um número inteiro positivo `N` e preciso inserir exatamente um dígito (de 0 a 9) em qualquer posição.

O número resultante precisa:

- Ser múltiplo de 9.
- Preservar todos os dígitos originais e sua ordem.
- Não possuir zeros à esquerda.
- Ser o menor número possível.

Um detalhe importante: como o número pode ter até 123456 dígitos, preciso trabalhar com strings, evitando converter o número inteiro completo para `int`.

---

## 2. Revisão matemática: divisibilidade por 9

Antes de pensar no código, preciso relembrar uma propriedade matemática:

**Um número é divisível por 9 quando a soma dos seus dígitos também é divisível por 9.**

Exemplos:

- 45 → 4 + 5 = 9
- 333 → 3 + 3 + 3 = 9
- 121212 → 1 + 2 + 1 + 2 + 1 + 2 = 9

Essa propriedade simplifica bastante o problema.

Em vez de testar diversos números para descobrir se são múltiplos de 9, podemos trabalhar diretamente com a soma dos dígitos.

### 2.1. Encontrando o dígito necessário

Primeiro, calculamos a soma dos dígitos de N.

Depois, descobrimos quanto falta para chegar ao próximo múltiplo de 9.

Para isso, utilizamos o operador módulo `%`, que retorna o resto de uma divisão.

Exemplo:

Se a soma dos dígitos for 14:

```python
14 % 9 = 5
```

Isso significa que faltam 4 para chegar ao próximo múltiplo de 9:

```text
9 - 5 = 4
```

Portanto, precisamos inserir o dígito 4.

A expressão utilizada no código é:

```python
digito = (9 - soma % 9) % 9
```

Por que existem dois operadores `% 9`?

- O primeiro calcula o resto da divisão da soma por 9.
- O segundo garante que o resultado seja um único dígito entre 0 e 8.

Por exemplo, se a soma já for 18:

```text
18 % 9 = 0
9 - 0 = 9
9 % 9 = 0
```

Nesse caso, inserimos o dígito 0, pois a soma já é múltipla de 9.

---

## 3. Como cheguei à solução

Depois de descobrir qual dígito precisamos inserir, surge uma segunda questão:

**Em qual posição devemos inserir esse dígito para obter o menor número possível?**

A estratégia é percorrer o número da esquerda para a direita.

Devemos inserir o novo dígito antes do primeiro dígito original que seja maior que ele.

Exemplo:

```text
N = 123
D = 2
```

Percorrendo os dígitos:

- 1: é menor que 2, então continuamos.
- 2: é igual a 2, então continuamos.
- 3: é maior que 2, então inserimos o novo 2 antes dele.

Resultado:

```text
1223
```

Se nenhum dígito original for maior que o novo dígito, inserimos o novo dígito no final.

### 3.1. Tratamento do zero à esquerda

Existe um caso especial: quando o dígito que precisamos inserir é zero.

Não podemos colocar zero na primeira posição, pois o resultado não pode ter zeros à esquerda.

Por isso, utilizamos a condição:

```python
if resultado or digito != 0:
```

Ela permite inserir o novo dígito quando já existe algum conteúdo no resultado ou quando o novo dígito não é zero.

---

## 4. Explicação do algoritmo

### 4.1. Entrada dos casos de teste

```python
t = int(input())

for caso in range(1, t + 1):
    n = input()
```

Recebemos a quantidade de casos de teste e, em seguida, cada número como string.

### 4.2. Soma dos dígitos

```python
soma = sum(int(d) for d in n)
```

Percorremos cada caractere da string, convertemos para inteiro e somamos os valores.

### 4.3. Cálculo do dígito

```python
digito = (9 - soma % 9) % 9
```

Descobrimos qual dígito precisamos inserir para que a soma seja múltipla de 9.

### 4.4. Construção do resultado

```python
resultado = ""
inseriu = False

for d in n:
    if not inseriu and int(d) > digito:
        if resultado or digito != 0:
            resultado += str(digito)
            inseriu = True

    resultado += d
```

Percorremos os dígitos originais.

Quando encontramos um dígito maior que o novo dígito, inserimos o novo valor antes dele.

A variável booleana `inseriu` controla se o novo dígito já foi adicionado.

Não interrompemos o `for`, pois precisamos continuar copiando todos os dígitos originais.

### 4.5. Caso não tenha encontrado uma posição

```python
if not inseriu:
    resultado += str(digito)
```

Se não encontramos nenhum dígito maior que o novo dígito, adicionamos o novo dígito ao final.

### 4.6. Saída

```python
print(f"Case #{caso}: {resultado}")
```

Imprimimos o resultado no formato exigido pelo problema.

---

## 5. Código completo

```python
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
```

---

## 6. Exemplos de execução

### Entrada

```text
3
5
33
12121
```

### Saída

```text
Case #1: 45
Case #2: 333
Case #3: 121212
```

Os resultados correspondem aos exemplos oficiais do problema.

---

## 7. Análise de complexidade

Considerando N com k dígitos:

- **Tempo:** O(k), pois percorremos os dígitos para calcular a soma e construir o resultado.
- **Espaço:** O(k), para armazenar a string de resultado.

A solução é adequada para o limite de até 123456 dígitos.

---

## 8. O que aprendi

Neste desafio, pratiquei:

- Propriedades matemáticas da divisibilidade por 9.
- Operador módulo `%`.
- Manipulação de strings.
- Estruturas de repetição `for`.
- Estruturas condicionais `if`.
- Operadores lógicos `and`, `or` e `not`.
- Variáveis booleanas para controlar estados.
- Análise de complexidade de algoritmos.