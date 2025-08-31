#include <stdio.h>

typedef struct
{
    char nome[100];
    float nota;
    float media;
} Pessoa;

int main()
{
    int alunos;
    printf("Digite o número total de alunos na turma: ");
    scanf("%d", &alunos);

    printf("Digite quantos instrumentos avaliativos foram utilizados: ");
    int instrumentos;
    scanf("%d", &instrumentos);

    Pessoa turma[alunos];

    FILE *arquivo = fopen("turma.txt", "w");
    if (arquivo == NULL)
    {
        printf("Erro ao abrir arquivo!\n");
        return 1;
    }

    fprintf(arquivo, "Boletim da Turma\n\n");

    for (int i = 0; i < alunos; i++)
    {
        printf("Digite o nome do %dº aluno: ", i + 1);
        scanf("%s", turma[i].nome);

        float soma = 0;
        fprintf(arquivo, "Aluno: %-20s | Notas: ", turma[i].nome);

        for (int k = 0; k < instrumentos; k++)
        {
            float nota;
            do
            {
                printf("Digite a nota %d (entre 0 e 10): ", k + 1);
                scanf("%f", &nota);

                if (nota < 0 || nota > 10)
                    printf("Nota inválida! Tente novamente.\n");
            } while (nota < 0 || nota > 10);

            soma += nota;
            fprintf(arquivo, "%.2f ", nota);
        }

        turma[i].media = soma / instrumentos;
        fprintf(arquivo, "| Média: %.2f\n", turma[i].media);
    }

    fclose(arquivo);

    printf("Dados salvos em turma.txt com sucesso!\n");

    return 0;
}