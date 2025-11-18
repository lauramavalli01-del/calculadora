#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>

#define MAX_STACK 512
#define PI 3.14159265358979323846

typedef struct {
    char data[MAX_STACK];
    int top;
} CharStack;

typedef struct {
    float data[MAX_STACK];
    int top;
} FloatStack;

typedef struct {
    char data[MAX_STACK][512];
    int top;
} StringStack;

void initCharStack(CharStack *s) {
    s->top = -1;
}

void initFloatStack(FloatStack *s) {
    s->top = -1;
}

void initStringStack(StringStack *s) {
    s->top = -1;
}

int isCharStackEmpty(CharStack *s) {
    return s->top == -1;
}

int isCharStackFull(CharStack *s) {
    return s->top == MAX_STACK - 1;
}

void pushChar(CharStack *s, char c) {
    if (!isCharStackFull(s)) {
        s->data[++(s->top)] = c;
    }
}

char popChar(CharStack *s) {
    if (!isCharStackEmpty(s)) {
        return s->data[(s->top)--];
    }
    return '\0';
}

char peekChar(CharStack *s) {
    if (!isCharStackEmpty(s)) {
        return s->data[s->top];
    }
    return '\0';
}

int isFloatStackEmpty(FloatStack *s) {
    return s->top == -1;
}

int isFloatStackFull(FloatStack *s) {
    return s->top == MAX_STACK - 1;
}

void pushFloat(FloatStack *s, float f) {
    if (!isFloatStackFull(s)) {
        s->data[++(s->top)] = f;
    }
}

float popFloat(FloatStack *s) {
    if (!isFloatStackEmpty(s)) {
        return s->data[(s->top)--];
    }
    return 0.0f;
}

int isStringStackEmpty(StringStack *s) {
    return s->top == -1;
}

int isStringStackFull(StringStack *s) {
    return s->top == MAX_STACK - 1;
}

void pushString(StringStack *s, const char *str) {
    if (!isStringStackFull(s)) {
        strcpy(s->data[++(s->top)], str);
    }
}

char* popString(StringStack *s) {
    if (!isStringStackEmpty(s)) {
        return s->data[(s->top)--];
    }
    return NULL;
}

int precedence(char op) {
    switch (op) {
        case '+':
        case '-':
            return 1;
        case '*':
        case '/':
        case '%':
            return 2;
        case '^':
            return 3;
        default:
            return 0;
    }
}

int isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '%' || c == '^';
}

int isSpecialFunction(const char *str, int *len) {
    if (strncmp(str, "raiz", 4) == 0) { *len = 4; return 1; }
    if (strncmp(str, "sen", 3) == 0) { *len = 3; return 1; }
    if (strncmp(str, "cos", 3) == 0) { *len = 3; return 1; }
    if (strncmp(str, "tg", 2) == 0) { *len = 2; return 1; }
    if (strncmp(str, "log", 3) == 0) { *len = 3; return 1; }
    return 0;
}

float degreesToRadians(float degrees) {
    return degrees * PI / 180.0f;
}

float getValorPosFixa(char *StrPosFixa) {
    FloatStack stack;
    initFloatStack(&stack);
    
    char strCopy[512];
    strcpy(strCopy, StrPosFixa);
    
    char *token = strtok(strCopy, " ");
    
    while (token != NULL) {
        
        if (isdigit(token[0]) || (token[0] == '-' && isdigit(token[1])) || token[0] == '.') {
            pushFloat(&stack, atof(token));
        }
        
        else if (strcmp(token, "raiz") == 0) {
            if (isFloatStackEmpty(&stack)) return NAN;
            float a = popFloat(&stack);
            if (a < 0) return NAN; 
            pushFloat(&stack, sqrtf(a));
        }
        else if (strcmp(token, "sen") == 0) {
            if (isFloatStackEmpty(&stack)) return NAN;
            float a = popFloat(&stack);
            pushFloat(&stack, sinf(degreesToRadians(a)));
        }
        else if (strcmp(token, "cos") == 0) {
            if (isFloatStackEmpty(&stack)) return NAN;
            float a = popFloat(&stack);
            pushFloat(&stack, cosf(degreesToRadians(a)));
        }
        else if (strcmp(token, "tg") == 0) {
            if (isFloatStackEmpty(&stack)) return NAN;
            float a = popFloat(&stack);
            float rad = degreesToRadians(a);
            
            if (fabsf(cosf(rad)) < 1e-6) return NAN;
            pushFloat(&stack, tanf(rad));
        }
        else if (strcmp(token, "log") == 0) {
            if (isFloatStackEmpty(&stack)) return NAN;
            float a = popFloat(&stack);
            if (a <= 0) return NAN;
            pushFloat(&stack, log10f(a));
        }
        
        else if (isOperator(token[0]) && strlen(token) == 1) {
            if (isFloatStackEmpty(&stack)) return NAN;
            float b = popFloat(&stack);
            if (isFloatStackEmpty(&stack)) return NAN;
            float a = popFloat(&stack);
            
            switch (token[0]) {
                case '+': pushFloat(&stack, a + b); break;
                case '-': pushFloat(&stack, a - b); break;
                case '*': pushFloat(&stack, a * b); break;
                case '/': 
                    if (b == 0) return NAN;
                    pushFloat(&stack, a / b); 
                    break;
                case '%': 
                    if (b == 0) return NAN; 
                    pushFloat(&stack, fmodf(a, b)); 
                    break;
                case '^': pushFloat(&stack, powf(a, b)); break;
            }
        }
        else {
            return NAN;
        }
        
        token = strtok(NULL, " ");
    }
    
    if (isFloatStackEmpty(&stack) || stack.top != 0) {
        return NAN;
    }
    
    return popFloat(&stack);
}


char * getFormaInFixa(char *Str) {
    static char result[512];
    StringStack stack;
    initStringStack(&stack);
    
    char strCopy[512];
    strcpy(strCopy, Str);
    
    char *token = strtok(strCopy, " ");
    char temp[512];
    
    while (token != NULL) {
  
        if (isdigit(token[0]) || (token[0] == '-' && isdigit(token[1])) || token[0] == '.') {
            pushString(&stack, token);
        }
  
        else if (strcmp(token, "raiz") == 0 || strcmp(token, "sen") == 0 || 
                 strcmp(token, "cos") == 0 || strcmp(token, "tg") == 0 || 
                 strcmp(token, "log") == 0) {
            if (isStringStackEmpty(&stack)) return NULL;
            
            char *operand = popString(&stack);
            const char *funcName = token;
            
            if (strcmp(funcName, "raiz") == 0) {
                snprintf(temp, sizeof(temp), "raiz(%s)", operand);
            } else {
                snprintf(temp, sizeof(temp), "%s(%s)", funcName, operand);
            }
            pushString(&stack, temp);
        }

        else if (isOperator(token[0]) && strlen(token) == 1) {
            if (isStringStackEmpty(&stack)) return NULL;
            char *b = popString(&stack);
            if (isStringStackEmpty(&stack)) return NULL;
            char *a = popString(&stack);
            
            snprintf(temp, sizeof(temp), "(%s%c%s)", a, token[0], b);
            pushString(&stack, temp);
        }
        else {
            return NULL; 
        }
        
        token = strtok(NULL, " ");
    }
    
    if (isStringStackEmpty(&stack) || stack.top != 0) {
        return NULL;
    }
    
    char *final = popString(&stack);
    
    int len = strlen(final);
    if (final[0] == '(' && final[len-1] == ')') {
       
        int balance = 1;
        int shouldRemove = 1;
        
        for (int i = 1; i < len - 1; i++) {
            if (final[i] == '(') balance++;
            else if (final[i] == ')') balance--;
            
            if (balance == 0) {
                shouldRemove = 0;
                break;
            }
        }
        
        if (shouldRemove && balance == 1) {
            strncpy(result, final + 1, len - 2);
            result[len - 2] = '\0';
            return result;
        }
    }
    
    strcpy(result, final);
    return result;
}