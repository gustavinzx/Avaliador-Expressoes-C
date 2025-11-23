#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "calculadora.h"

// Define a pós-fixa do teste 5 que corresponde ao valor 109 da tabela.
#define POSFIXA_TESTE5 "9 5 4 8 2 * + * +" 

void testar(char *posFixa, char *esperadoInfixa, float esperadoValor, int id) {
    printf("=== Teste %d ===\n", id);
    printf("Entrada (Pos-fixa): %s\n", posFixa);
    
    char *infixa = getFormaInFixa(posFixa);
    float valor = getValorPosFixa(posFixa);
    
    // Formatação segura de NAN/INF para o terminal
    char valCalculado[20], valEsperado[20];
    if (isnan(valor)) strcpy(valCalculado, "NAN");
    else if (isinf(valor)) strcpy(valCalculado, "INF");
    else snprintf(valCalculado, 20, "%.2f", valor);

    if (isnan(esperadoValor)) strcpy(valEsperado, "NAN");
    else if (isinf(esperadoValor)) strcpy(valEsperado, "INF");
    else snprintf(valEsperado, 20, "%.2f", esperadoValor);
    
    // Assegura que a saída do terminal mostre o valor esperado formatado
    printf("Infixa Gerada:    %s\n", infixa ? infixa : "NULL");
    printf("Infixa Esperada:  %s\n", esperadoInfixa);
    printf("Valor Calculado:  %s\n", valCalculado);
    printf("Valor Esperado:   %s\n", valEsperado); // Aqui está o valor esperado formatado

    // Teste de Conformidade (Lógica)
    int conversao_ok = 0;
    if (infixa && strcmp(infixa, esperadoInfixa) == 0) conversao_ok = 1;
    if (!infixa && strcmp("NULL", esperadoInfixa) == 0) conversao_ok = 1;
    
    int valor_ok = 0;
    if (isnan(valor) && isnan(esperadoValor)) valor_ok = 1;
    else if (isinf(valor) && isinf(esperadoValor)) valor_ok = 1;
    else if (fabs(valor - esperadoValor) < 0.01) valor_ok = 1;

    if (conversao_ok && valor_ok) printf("Resultado: [CONVERSAO E VALOR OK]\n");
    else printf("Resultado: [CONVERSAO OU VALOR DIVERGENTE]\n");
    
    if (infixa) free(infixa);
    printf("\n");
}

int main() {
    printf("=== BATERIA DE TESTES COMPLETOS ===\n\n");
    
    // --- Testes da Tabela Obrigatória (com Infixa sem espaços para conformidade) ---
    // Posfixa: 3 4 + 5 * | Infixa Esperada: (3+4)*5 | Valor Esperado: 35.0
    testar("3 4 + 5 *", "(3+4)*5", 35.0, 1);

    // Posfixa: 7 2 * 4 + | Infixa Esperada: 7*2+4 | Valor Esperado: 18.0
    testar("7 2 * 4 +", "7*2+4", 18.0, 2);

    // Posfixa: 8 5 2 4 + * + | Infixa Esperada: 8+5*(2+4) | Valor Esperado: 38.0
    testar("8 5 2 4 + * +", "8+5*(2+4)", 38.0, 3);

    // Posfixa: 6 2 / 3 + 4 * | Infixa Esperada: (6/2+3)*4 | Valor Esperado: 24.0
    testar("6 2 / 3 + 4 *", "(6/2+3)*4", 24.0, 4);

    // Posfixa: 9 5 4 8 2 * + * + | Infixa Esperada: 9+5*(4+8*2) | Valor Esperado: 109.0
    testar(POSFIXA_TESTE5, "9+5*(4+8*2)", 109.0, 5);

    // Posfixa: 2 3 + log 5 / | Infixa Esperada: log(2+3)/5 | Valor Esperado: ~0.14
    testar("2 3 + log 5 /", "log(2+3)/5", 0.13979, 6);

    // Posfixa: 10 log 3 ^ 2 + | Infixa Esperada: log(10)^3+2 | Valor Esperado: 3.0
    testar("10 log 3 ^ 2 +", "log(10)^3+2", 3.0, 7);

    // Posfixa: 45 60 + 30 cos * | Infixa Esperada: (45+60)*cos(30) | Valor Esperado: 90.93
    testar("45 60 + 30 cos *", "(45+60)*cos(30)", 90.93, 8);

    // Posfixa: 0.5 45 sen 2 ^ + | Infixa Esperada: 0.5+sen(45)^2 | Valor Esperado: 1.0
    testar("0.5 45 sen 2 ^ +", "0.5+sen(45)^2", 1.0, 9); 

    // --- Testes de Robustez (Associatividade e Erros) ---
    printf("\n=== Testes de Robustez ===\n");
    
    // Teste 10: Associatividade da Subtração (Espera parênteses)
    testar("4 2 - 3 -", "(4-2)-3", -1.0, 10); 
    
    // Teste 11: Erro de Sintaxe (Operador Binário sem segundo operando)
    testar("7 +", "NULL", 0.0, 11);
    
    // Teste 12: Erro Matemático (Raiz de negativo)
    testar("-4 raiz", "raiz(-4)", NAN, 12); 

    return 0;
}