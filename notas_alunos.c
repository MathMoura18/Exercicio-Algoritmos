#define _CRT_SECURE_NO_WARNINGS /* permite usar scanf no Visual Studio */

#include <stdio.h>
#include <string.h>

#define MAX_ALUNOS 5
#define NUM_NOTAS 3
#define TAM_NOME 50
#define MEDIA_APROVACAO 7.0f

float calcularMedia(float n1, float n2, float n3) {
    return (n1 + n2 + n3) / NUM_NOTAS;
}

void limparEntrada(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

float lerNota(int numeroNota) {
    float nota;
    int ok;

    do {
        printf("  Nota %d (0 a 10): ", numeroNota);
        ok = scanf("%f", &nota);
        limparEntrada();
        if (ok != 1 || nota < 0 || nota > 10) {
            printf("  Nota invalida! Digite um valor entre 0 e 10.\n");
            ok = 0;
        }
    } while (!ok);

    return nota;
}

int main(void) {
    /* vetores que armazenam os dados dos alunos */
    char nomes[MAX_ALUNOS][TAM_NOME];
    float nota1[MAX_ALUNOS];
    float nota2[MAX_ALUNOS];
    float nota3[MAX_ALUNOS];
    float medias[MAX_ALUNOS];

    int quantidade = 0;
    int i;
    int indiceMaior;

    /* alunos: de 1 a 5 */
    while (quantidade < 1 || quantidade > MAX_ALUNOS) {
        printf("Quantos alunos deseja cadastrar (1 a %d)? ", MAX_ALUNOS);
        if (scanf("%d", &quantidade) != 1) {
            quantidade = 0;
        }
        limparEntrada();
        if (quantidade < 1 || quantidade > MAX_ALUNOS) {
            printf("Quantidade invalida!\n");
        }
    }

    for (i = 0; i < quantidade; i++) {
        printf("\nAluno %d\n", i + 1);
        printf("  Nome: ");
        if (fgets(nomes[i], TAM_NOME, stdin) == NULL) {
            nomes[i][0] = '\0';
        }
        nomes[i][strcspn(nomes[i], "\n")] = '\0'; /* remove o '\n' */

        nota1[i] = lerNota(1);
        nota2[i] = lerNota(2);
        nota3[i] = lerNota(3);

        medias[i] = calcularMedia(nota1[i], nota2[i], nota3[i]);
    }

    /* tabela */
    printf("\n%-20s %7s %7s %7s %7s   %-10s\n",
           "Nome", "Nota 1", "Nota 2", "Nota 3", "Media", "Situacao");
    printf("--------------------------------------------------------------------\n");

    indiceMaior = 0;
    for (i = 0; i < quantidade; i++) {
        printf("%-20s %7.1f %7.1f %7.1f %7.2f   ",
               nomes[i], nota1[i], nota2[i], nota3[i], medias[i]);

        if (medias[i] >= MEDIA_APROVACAO) {
            printf("Aprovado\n");
        } else {
            printf("Reprovado\n");
        }

        if (medias[i] > medias[indiceMaior]) {
            indiceMaior = i;
        }
    }

    printf("--------------------------------------------------------------------\n");
    printf("\nAluno com a maior media da turma: %s (media %.2f)\n",
           nomes[indiceMaior], medias[indiceMaior]);

    /* Espera o usuario antes de fechar, para a janela nao sumir ao executar o .exe */
    printf("\nPressione Enter para sair...");
    getchar();

    return 0;
}
