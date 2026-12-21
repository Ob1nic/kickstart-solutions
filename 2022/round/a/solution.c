#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX 123500

int main() {
    int t;
    scanf("%d", &t);

    for (int caso = 1; caso <= t; caso++) {
        char n[MAX];
        char resultado[MAX + 1];

        scanf("%s", n);

        int soma = 0;

        // Somar os digitos de N
        for (int i = 0; n[i] != '\0'; i++) {
            soma += n[i] - '0';
        }

        // Descobrir o digito que precisa ser inserido
        int digito = (9 - soma % 9) % 9;

        int inseriu = 0;
        int j = 0;

        // Percorrer N da esquerda para a direita
        for (int i = 0; n[i] != '\0'; i++) {

            if (!inseriu && (n[i] - '0') > digito) {

                if (j > 0 || digito != 0) {
                    resultado[j++] = digito + '0';
                    inseriu = 1;
                }
            }

            resultado[j++] = n[i];
        }

        // Se ainda nao inseriu, acrescentar no final
        if (!inseriu) {
            resultado[j++] = digito + '0';
        }

        resultado[j] = '\0';

        printf("Case #%d: %s\n", caso, resultado);
    }

    return 0;
}