/*
 * Super Trunfo de Países - Implementação em C
 * Critérios: cadastro/exibição de cartas, operadores matemáticos,
 * operadores relacionais e modificadores de tipo.
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_CARTAS     40
#define TAM_NOME       50
#define TAM_CAPITAL    50
#define TAM_CODIGO     20

/* Modificadores de tipo: unsigned long int para população (números grandes) */
typedef struct {
    char            nome[TAM_NOME];
    char            codigo[TAM_CODIGO];
    char            estado[TAM_NOME];
    char            pais[TAM_NOME];
    char            capital[TAM_CAPITAL];
    unsigned long int populacao;   /* habitantes */
    double          area_km2;     /* área em km² */
    double          pib_bilhoes;  /* PIB em bilhões USD */
    unsigned int    pontos_turisticos;
    unsigned int    ano_fundacao;
} CartaPais;

/* Protótipos */
void cadastrar_carta(CartaPais *cartas, int *n);
void exibir_carta(const CartaPais *c, int indice);
void exibir_todas(const CartaPais *cartas, int n);
void exibir_informacoes_basicas(const CartaPais *cartas, int n);

/* Funções que usam operadores matemáticos */
double calcular_densidade(unsigned long int pop, double area);
double calcular_pib_per_capita(unsigned long int pop, double pib_bilhoes);
float calcular_super_poder(const CartaPais *c, double densidade, double pib_per_capita);
void estatisticas_cartas(const CartaPais *cartas, int n);

/* Funções que usam operadores relacionais (comparação no jogo) */
int comparar_populacao(const CartaPais *a, const CartaPais *b);
int comparar_area(const CartaPais *a, const CartaPais *b);
int comparar_pib(const CartaPais *a, const CartaPais *b);
int comparar_ano(const CartaPais *a, const CartaPais *b);
void jogar_rodada(const CartaPais *cartas, int n);

/* Desafio final: comparar duas cartas em todos os atributos */
void desafio_final_comparar_duas_cartas(void);

int main(void) {
    CartaPais cartas[MAX_CARTAS];
    int num_cartas = 0;
    int opcao;

    do {
        printf("\n=== SUPER TRUNFO DE PAÍSES ===\n");
        printf("1 - Cadastrar nova carta\n");
        printf("2 - Exibir todas as cartas (informações básicas)\n");
        printf("3 - Estatísticas (operadores matemáticos)\n");
        printf("4 - Jogar uma rodada (operadores relacionais)\n");
        printf("5 - Desafio final: comparar duas cartas\n");
        printf("0 - Sair\n");
        printf("Opção: ");
        scanf("%d", &opcao);
        getchar();

        switch (opcao) {
            case 1:
                cadastrar_carta(cartas, &num_cartas);
                break;
            case 2:
                exibir_informacoes_basicas(cartas, num_cartas);
                break;
            case 3:
                estatisticas_cartas(cartas, num_cartas);
                break;
            case 4:
                jogar_rodada(cartas, num_cartas);
                break;
            case 5:
                desafio_final_comparar_duas_cartas();
                break;
            case 0:
                printf("Encerrando.\n");
                break;
            default:
                printf("Opção inválida.\n");
        }
    } while (opcao != 0);

    return 0;
}

/* --- Cadastro e exibição (critério 1) --- */
void cadastrar_carta(CartaPais *cartas, int *n) {
    if (*n >= MAX_CARTAS) {
        printf("Máximo de %d cartas atingido.\n", MAX_CARTAS);
        return;
    }

    CartaPais *c = &cartas[*n];
    printf("\n--- Nova carta ---\n");

    printf("Nome: ");
    fgets(c->nome, TAM_NOME, stdin);
    c->nome[strcspn(c->nome, "\n")] = '\0';

    printf("Código: ");
    fgets(c->codigo, TAM_CODIGO, stdin);
    c->codigo[strcspn(c->codigo, "\n")] = '\0';

    printf("Estado/País: ");
    fgets(c->estado, TAM_NOME, stdin);
    c->estado[strcspn(c->estado, "\n")] = '\0';

    printf("País: ");
    fgets(c->pais, TAM_NOME, stdin);
    c->pais[strcspn(c->pais, "\n")] = '\0';

    printf("Capital: ");
    fgets(c->capital, TAM_CAPITAL, stdin);
    c->capital[strcspn(c->capital, "\n")] = '\0';

    printf("População (habitantes): ");
    scanf("%lu", &c->populacao);

    printf("Área (km²): ");
    scanf("%lf", &c->area_km2);

    printf("PIB (bilhões USD): ");
    scanf("%lf", &c->pib_bilhoes);

    printf("Pontos turísticos: ");
    scanf("%u", &c->pontos_turisticos);

    printf("Ano de fundação (aprox.): ");
    scanf("%u", &c->ano_fundacao);

    (*n)++;
    printf("Carta cadastrada com sucesso.\n");
}

void exibir_carta(const CartaPais *c, int indice) {
    printf("\n[ Carta %d ]\n", indice + 1);
    printf("  Nome: %s\n", c->nome);
    printf("  Código: %s\n", c->codigo);
    printf("  Estado: %s\n", c->estado);
    printf("  País: %s\n", c->pais);
    printf("  Capital: %s\n", c->capital);
    printf("  População: %lu hab.\n", (unsigned long)c->populacao);
    printf("  Área: %.2f km²\n", c->area_km2);
    printf("  PIB: %.2f bilhões USD\n", c->pib_bilhoes);
    printf("  Pontos turísticos: %u\n", c->pontos_turisticos);
    printf("  Ano fundação: %u\n", c->ano_fundacao);
}

void exibir_todas(const CartaPais *cartas, int n) {
    for (int i = 0; i < n; i++)
        exibir_carta(&cartas[i], i);
}

void exibir_informacoes_basicas(const CartaPais *cartas, int n) {
    if (n == 0) {
        printf("Nenhuma carta cadastrada.\n");
        return;
    }
    printf("\n--- Informações básicas das cartas ---\n");
    exibir_todas(cartas, n);
}

/* --- Operadores matemáticos (critério 2) --- */
double calcular_densidade(unsigned long int pop, double area) {
    if (area <= 0.0) return 0.0;
    return (double)pop / area;  /* hab/km² */
}

double calcular_pib_per_capita(unsigned long int pop, double pib_bilhoes) {
    if (pop == 0UL) return 0.0;
    /* PIB em bilhões, pop em unidades -> per capita em USD (aproximado) */
    return (pib_bilhoes * 1e9) / (double)pop;
}

/* Super Poder: soma de todos os atributos numéricos + inverso da densidade (float) */
float calcular_super_poder(const CartaPais *c, double densidade, double pib_per_capita) {
    float sp = (float)c->populacao + (float)c->area_km2 + (float)c->pib_bilhoes
             + (float)c->pontos_turisticos + (float)pib_per_capita;
    if (densidade > 0.0)
        sp += (float)(1.0 / densidade);  /* menor densidade -> maior poder */
    return sp;
}

void estatisticas_cartas(const CartaPais *cartas, int n) {
    if (n == 0) {
        printf("Nenhuma carta para calcular estatísticas.\n");
        return;
    }

    unsigned long soma_pop = 0UL;
    double soma_area = 0.0;
    double soma_pib = 0.0;

    for (int i = 0; i < n; i++) {
        soma_pop += cartas[i].populacao;       /* operador + */
        soma_area += cartas[i].area_km2;
        soma_pib  += cartas[i].pib_bilhoes;
    }

    double media_pop = (double)soma_pop / (double)n;  /* operador / */
    double media_area = soma_area / (double)n;
    double media_pib = soma_pib / (double)n;

    printf("\n--- Estatísticas (operadores matemáticos) ---\n");
    printf("Total de cartas: %d\n", n);
    printf("Soma população: %lu hab.\n", soma_pop);
    printf("Soma área: %.2f km²\n", soma_area);
    printf("Soma PIB: %.2f bilhões USD\n", soma_pib);
    printf("Média população: %.0f hab.\n", media_pop);
    printf("Média área: %.2f km²\n", media_area);
    printf("Média PIB: %.2f bilhões USD\n", media_pib);

    printf("\nDensidade e PIB per capita por carta:\n");
    for (int i = 0; i < n; i++) {
        double dens = calcular_densidade(cartas[i].populacao, cartas[i].area_km2);
        double pib_capita = calcular_pib_per_capita(cartas[i].populacao, cartas[i].pib_bilhoes);
        printf("  %s: densidade %.2f hab/km², PIB per capita ~%.0f USD\n",
               cartas[i].pais, dens, pib_capita);
    }
}

/* --- Operadores relacionais e tipo (critério 3) --- */
int comparar_populacao(const CartaPais *a, const CartaPais *b) {
    if (a->populacao > b->populacao) return 1;   /* A ganha */
    if (a->populacao < b->populacao) return -1;  /* B ganha */
    return 0; /* empate */
}

int comparar_area(const CartaPais *a, const CartaPais *b) {
    if (a->area_km2 > b->area_km2) return 1;
    if (a->area_km2 < b->area_km2) return -1;
    return 0;
}

int comparar_pib(const CartaPais *a, const CartaPais *b) {
    if (a->pib_bilhoes > b->pib_bilhoes) return 1;
    if (a->pib_bilhoes < b->pib_bilhoes) return -1;
    return 0;
}

int comparar_ano(const CartaPais *a, const CartaPais *b) {
    /* País mais antigo (menor ano) pode ser critério "maior é melhor" invertido */
    if (a->ano_fundacao < b->ano_fundacao) return 1;   /* A mais antigo */
    if (a->ano_fundacao > b->ano_fundacao) return -1;
    return 0;
}

void jogar_rodada(const CartaPais *cartas, int n) {
    if (n < 2) {
        printf("Cadastre pelo menos 2 cartas para jogar.\n");
        return;
    }

    int idx_a, idx_b, criterio;
    printf("\n--- Jogar rodada (operadores relacionais) ---\n");
    printf("Cartas disponíveis: 0 a %d\n", n - 1);
    printf("Escolha índice da carta do Jogador 1: ");
    scanf("%d", &idx_a);
    printf("Escolha índice da carta do Jogador 2: ");
    scanf("%d", &idx_b);

    if (idx_a < 0 || idx_a >= n || idx_b < 0 || idx_b >= n || idx_a == idx_b) {
        printf("Índices inválidos.\n");
        return;
    }

    const CartaPais *a = &cartas[idx_a];
    const CartaPais *b = &cartas[idx_b];

    printf("\nCritério: 1=População 2=Área 3=PIB 4=Ano (mais antigo ganha)\n");
    printf("Escolha: ");
    scanf("%d", &criterio);

    int resultado;
    switch (criterio) {
        case 1: resultado = comparar_populacao(a, b); break;
        case 2: resultado = comparar_area(a, b); break;
        case 3: resultado = comparar_pib(a, b); break;
        case 4: resultado = comparar_ano(a, b); break;
        default:
            printf("Critério inválido.\n");
            return;
    }

    printf("\nJogador 1: %s | Jogador 2: %s\n", a->pais, b->pais);
    if (resultado > 0)
        printf("Vencedor da rodada: Jogador 1 (%s)\n", a->pais);
    else if (resultado < 0)
        printf("Vencedor da rodada: Jogador 2 (%s)\n", b->pais);
    else
        printf("Empate!\n");
}

/* --- Desafio final: inserir 2 cartas, calcular derivados, comparar e exibir --- */
static void ler_uma_carta(CartaPais *c) {
    printf("Nome: ");
    fgets(c->nome, TAM_NOME, stdin);
    c->nome[strcspn(c->nome, "\n")] = '\0';
    printf("Código: ");
    fgets(c->codigo, TAM_CODIGO, stdin);
    c->codigo[strcspn(c->codigo, "\n")] = '\0';
    printf("Estado: ");
    fgets(c->estado, TAM_NOME, stdin);
    c->estado[strcspn(c->estado, "\n")] = '\0';
    printf("País: ");
    fgets(c->pais, TAM_NOME, stdin);
    c->pais[strcspn(c->pais, "\n")] = '\0';
    printf("Capital: ");
    fgets(c->capital, TAM_CAPITAL, stdin);
    c->capital[strcspn(c->capital, "\n")] = '\0';
    printf("População (habitantes): ");
    scanf("%lu", &c->populacao);
    printf("Área (km²): ");
    scanf("%lf", &c->area_km2);
    printf("PIB (bilhões USD): ");
    scanf("%lf", &c->pib_bilhoes);
    printf("Pontos turísticos: ");
    scanf("%u", &c->pontos_turisticos);
    printf("Ano de fundação (aprox.): ");
    scanf("%u", &c->ano_fundacao);
    getchar();
}

void desafio_final_comparar_duas_cartas(void) {
    CartaPais c1, c2;
    double d1, d2, pib1, pib2;
    float sp1, sp2;
    int resultado;

    printf("\n=== DESAFIO FINAL - Comparar duas cartas ===\n\n");
    printf("--- Carta 1 ---\n");
    ler_uma_carta(&c1);
    printf("\n--- Carta 2 ---\n");
    ler_uma_carta(&c2);

    /* Calcular densidade e PIB per capita para cada carta */
    d1 = calcular_densidade(c1.populacao, c1.area_km2);
    d2 = calcular_densidade(c2.populacao, c2.area_km2);
    pib1 = calcular_pib_per_capita(c1.populacao, c1.pib_bilhoes);
    pib2 = calcular_pib_per_capita(c2.populacao, c2.pib_bilhoes);
    sp1 = calcular_super_poder(&c1, d1, pib1);
    sp2 = calcular_super_poder(&c2, d2, pib2);

    /* Exibir resultados das comparações (1 = Carta 1 vence, 0 = Carta 2 vence) */
    printf("\nComparação de Cartas:\n\n");

    resultado = (c1.populacao > c2.populacao) ? 1 : 0;
    printf("População: Carta %d venceu (%d)\n", resultado ? 1 : 2, resultado);

    resultado = (c1.area_km2 > c2.area_km2) ? 1 : 0;
    printf("Área: Carta %d venceu (%d)\n", resultado ? 1 : 2, resultado);

    resultado = (c1.pib_bilhoes > c2.pib_bilhoes) ? 1 : 0;
    printf("PIB: Carta %d venceu (%d)\n", resultado ? 1 : 2, resultado);

    resultado = (c1.pontos_turisticos > c2.pontos_turisticos) ? 1 : 0;
    printf("Pontos Turísticos: Carta %d venceu (%d)\n", resultado ? 1 : 2, resultado);

    /* Densidade: menor valor vence */
    resultado = (d1 < d2) ? 1 : 0;
    printf("Densidade Populacional: Carta %d venceu (%d)\n", resultado ? 1 : 2, resultado);

    resultado = (pib1 > pib2) ? 1 : 0;
    printf("PIB per Capita: Carta %d venceu (%d)\n", resultado ? 1 : 2, resultado);

    resultado = (sp1 > sp2) ? 1 : 0;
    printf("Super Poder: Carta %d venceu (%d)\n", resultado ? 1 : 2, resultado);
}
