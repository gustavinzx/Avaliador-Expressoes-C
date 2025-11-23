#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "calculadora.h"

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// ===================================================
//              ESTRUTURAS E FUNÇÕES AUXILIARES
// ===================================================

// Estruturas de Pilha (implementação de lista encadeada)
typedef struct NodeVal {
    float data;
    struct NodeVal *next;
} NodeVal;

typedef struct NodeStr {
    char *str;
    int prec; // Precedência do operador principal desta sub-expressão
    struct NodeStr *next;
} NodeStr;

// Funções de Pilha e Memória
static void pushVal(NodeVal **top, float v) {
    NodeVal *novo = (NodeVal*)malloc(sizeof(NodeVal));
    if (novo) { novo->data = v; novo->next = *top; *top = novo; }
}
static float popVal(NodeVal **top) {
    if (!*top) return 0.0;
    NodeVal *temp = *top; float v = temp->data; *top = temp->next; free(temp);
    return v;
}
static void liberaPilhaVal(NodeVal *top) {
    while (top) { NodeVal *temp = top; top = top->next; free(temp); }
}
static void pushStr(NodeStr **top, char *s, int p) {
    NodeStr *novo = (NodeStr*)malloc(sizeof(NodeStr));
    if (novo) { novo->str = strdup(s); novo->prec = p; novo->next = *top; *top = novo; }
}
static NodeStr* popStr(NodeStr **top) {
    if (!*top) return NULL;
    NodeStr *temp = *top; *top = temp->next; return temp;
}
static void liberaPilhaStr(NodeStr *top) {
    while (top) { NodeStr *tmp = top; top = top->next; if (tmp->str) free(tmp->str); free(tmp); }
}

// Precedência
static int getPrecedencia(char *op) {
    if (strcmp(op, "^") == 0) return 4;
    if (strcmp(op, "raiz")==0 || strcmp(op,"sen")==0 || strcmp(op, "cos")==0 || strcmp(op,"tg")==0 || strcmp(op, "log")==0) return 4;
    if (strcmp(op, "*")==0 || strcmp(op,"/")==0 || strcmp(op,"%")==0) return 3;
    if (strcmp(op, "+")==0 || strcmp(op,"-")==0) return 2;
    return 5;
}

// Checagem de Operando (MODIFICADO)
static int isOperand(const char *token) {
    int i = 0;
    if (token[0] == '-') i++;
    int temDigito = 0; int temPonto = 0;
    for (; token[i] != '\0'; i++) {
        // Substituição de isdigit(token[i]) pela comparação direta ASCII
        if (token[i] >= '0' && token[i] <= '9') { 
            temDigito = 1; 
        } 
        else if (token[i] == '.') { 
            if (temPonto) return 0; 
            temPonto = 1; 
        }
        else { return 0; }
    }
    return temDigito;
}

// ===================================================
//              FUNÇÕES PRINCIPAIS
// ===================================================

float getValorPosFixa(char *StrPosFixa) {
    if (!StrPosFixa || strlen(StrPosFixa) == 0) return 0.0;
    char *copia = strdup(StrPosFixa);
    NodeVal *pilha = NULL;
    char *token = strtok(copia, " ");

    while (token != NULL) {
        if (isOperand(token)) {
            pushVal(&pilha, atof(token));
        } else {
            // Operações e Funções
            if (strcmp(token, "raiz")==0 || strcmp(token, "sen")==0 || strcmp(token, "cos")==0 || strcmp(token, "tg")==0 || strcmp(token, "log")==0) {
                if (!pilha) { liberaPilhaVal(pilha); free(copia); return 0.0; } 
                float v = popVal(&pilha);
                if (strcmp(token, "raiz")==0) pushVal(&pilha, (v < 0) ? NAN : sqrt(v));
                else if (strcmp(token, "sen")==0) pushVal(&pilha, sin(v * M_PI / 180.0));
                else if (strcmp(token, "cos")==0) pushVal(&pilha, cos(v * M_PI / 180.0));
                else if (strcmp(token, "tg")==0) pushVal(&pilha, tan(v * M_PI / 180.0));
                else if (strcmp(token, "log")==0) pushVal(&pilha, (v <= 0) ? NAN : log10(v));
            } else {
                if (!pilha || !pilha->next) { liberaPilhaVal(pilha); free(copia); return 0.0; }
                float v2 = popVal(&pilha); float v1 = popVal(&pilha);
                if (strcmp(token, "+")==0) pushVal(&pilha, v1+v2);
                else if (strcmp(token, "-")==0) pushVal(&pilha, v1-v2);
                else if (strcmp(token, "*")==0) pushVal(&pilha, v1*v2);
                else if (strcmp(token, "/")==0) pushVal(&pilha, (v2 == 0) ? INFINITY : v1/v2);
                else if (strcmp(token, "^")==0) pushVal(&pilha, pow(v1, v2));
                else if (strcmp(token, "%")==0) pushVal(&pilha, fmod(v1, v2));
            }
        }
        token = strtok(NULL, " ");
    }
    float resultado = 0.0;
    if (pilha && !pilha->next) { resultado = popVal(&pilha); } else { liberaPilhaVal(pilha); }
    free(copia);
    return resultado;
}

char *getFormaInFixa(char *Str) {
    if (!Str || strlen(Str) == 0) return NULL;
    char *copia = strdup(Str);
    NodeStr *pilha = NULL; char *token = strtok(copia, " "); char buffer[512];

    while (token != NULL) {
        if (isOperand(token)) { pushStr(&pilha, token, 5); } 
        else {
            int precAtual = getPrecedencia(token);
            if (precAtual == 4 && (strcmp(token, "raiz")==0 || strcmp(token,"sen")==0 || strcmp(token, "cos")==0 || strcmp(token,"tg")==0 || strcmp(token, "log")==0)) {
                if (!pilha) { free(copia); liberaPilhaStr(pilha); return NULL; }
                NodeStr *opA = popStr(&pilha);
                snprintf(buffer, sizeof(buffer), "%s(%s)", token, opA->str);
                pushStr(&pilha, buffer, precAtual); free(opA->str); free(opA);
            } else {
                if (!pilha || !pilha->next) { liberaPilhaStr(pilha); free(copia); return NULL; }
                NodeStr *opB = popStr(&pilha); NodeStr *opA = popStr(&pilha);
                char partA[256], partB[256];
                
                // Lado Esquerdo (A)
                int precisaParentesesA = opA->prec < precAtual || 
                                         (opA->prec == precAtual && (strcmp(token, "-")==0 || strcmp(token, "/")==0 || strcmp(token, "%")==0));
                if (precisaParentesesA)
                    snprintf(partA, sizeof(partA), "(%s)", opA->str);
                else
                    strncpy(partA, opA->str, sizeof(partA)-1), partA[sizeof(partA)-1]=0;
                
                // Lado Direito (B)
                int precisaParentesesB = opB->prec < precAtual ||
                    (opB->prec == precAtual && (strcmp(token, "/")==0 || strcmp(token, "-")==0 || strcmp(token, "^")==0));
                if (precisaParentesesB)
                    snprintf(partB, sizeof(partB), "(%s)", opB->str);
                else
                    strncpy(partB, opB->str, sizeof(partB)-1), partB[sizeof(partB)-1]=0;

                snprintf(buffer, sizeof(buffer), "%s%s%s", partA, token, partB);
                pushStr(&pilha, buffer, precAtual); free(opA->str); free(opA); free(opB->str); free(opB);
            }
        }
        token = strtok(NULL, " ");
    }
    NodeStr *res = NULL;
    if (pilha && !pilha->next) { res = popStr(&pilha); } else { liberaPilhaStr(pilha); }
    free(copia);
    if (res) { char *finalStr = strdup(res->str); free(res->str); free(res); return finalStr; }
    return NULL;
}