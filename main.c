#include <stdio.h>
#include <string.h>
#include "expressao.h"

void testExpression(const char *posFixa, const char *expectedInFixa, float expectedValue) {
    printf("Teste: %s\n", posFixa);
    
    char tempPosFixa[512];
    strcpy(tempPosFixa, posFixa);
    
    char *inFixa = getFormaInFixa(tempPosFixa);
    if (inFixa != NULL) {
        printf("  Infixa obtida: %s\n", inFixa);
        printf("  Infixa esperada: %s\n", expectedInFixa);
        printf("  Conversão: %s\n", strcmp(inFixa, expectedInFixa) == 0 ? "CORRETA" : "INCORRETA");
    } else {
        printf("  ERRO na conversão para infixa!\n");
    }
    
    strcpy(tempPosFixa, posFixa); 
    float valor = getValorPosFixa(tempPosFixa);
    printf("  Valor obtido: %.6f\n", valor);
    printf("  Valor esperado: %.6f\n", expectedValue);
    printf("  Cálculo: %s\n\n", fabs(valor - expectedValue) < 0.01 ? "CORRETO" : "INCORRETO");
}

int main() {
    printf("=== AVALIADOR DE EXPRESSÕES NUMÉRICAS ===\n\n");
    
    testExpression("3 4 + 5 *", "(3+4)*5", 35.0f);
    testExpression("7 2 * 4 +", "7*2+4", 18.0f);
    testExpression("8 5 2 4 + * +", "8+5*(2+4)", 38.0f);
    testExpression("6 2 / 3 + 4 *", "(6/2+3)*4", 24.0f);
    testExpression("9 5 2 8 * 4 + * +", "9+5*(4+8*2)", 109.0f);
    testExpression("2 3 + log 5 /", "log(2+3)/5", 0.139794f);
    testExpression("10 log 3 ^ 2 +", "(log10)^3+2", 3.0f);
    testExpression("45 60 + 30 cos *", "(45+60)*cos30", 90.929726f);
    testExpression("0.5 45 sen 2 ^ +", "sen45^2+0.5", 1.0f);
    

    printf("=== TESTES ADICIONAIS ===\n\n");
    testExpression("5 3 -", "5-3", 2.0f);
    testExpression("4 2 /", "4/2", 2.0f);
    testExpression("2 3 ^", "2^3", 8.0f);
    testExpression("9 raiz", "raiz9", 3.0f);
    testExpression("30 sen", "sen30", 0.5f);
    testExpression("60 cos", "cos60", 0.5f);
    testExpression("100 log", "log100", 2.0f);
    
    return 0;
}