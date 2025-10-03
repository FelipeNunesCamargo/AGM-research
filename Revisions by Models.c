#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>


//defines boolean values.
#ifndef bool 
typedef enum _bool {
  false, true
} bool;
#endif

//defines the model structure.
typedef struct {
    bool** W;
    int* preferencias;
} modelo;

//formulas are recieved without the outhermost parenthesis and without spaces
//atoms are pn (ex: p0, p1, p97 etc.). The connectives are negation: '~x', conjunction: '(x&y)', disjunction: '(xvy)' and implication: '(x>y)'. 


//Reeds the revised formula.
char* le_e_aloca_formula(){
    char* formula = (char*)calloc(100, sizeof(char));
    printf("Write the formula to be revised.\n Omit the outhermost parenthesis and only them.\n Use '~','&','v','>' for the propositional connectives.\nDo not use spaces or any sort of puntuation.\n");
    printf("Formula: ");scanf("%99s", formula); 
    return formula;
}

//Exponentiation
double pow(double base, double expoente){
    int saida = 1;
    for (int i=0; i<expoente; i++){
    saida = saida*base;
    }
    return saida;
}

//Generates a model and assings valuations to worlds
modelo* cria_e_aloca_modelo(int nvar){
    int nmun= pow(2,nvar);
    modelo* m=(modelo*)calloc(1, sizeof(modelo));
    m->W=(bool**)calloc(nmun, sizeof(bool*));
    for(int i=0; i<nmun; i++){
      m->W[i]=(bool*)calloc(nvar, sizeof(bool));}
    int npartes;
    int qppartes;
    for (int i = 0; i < nvar; i++){
        npartes= pow(2, (i+1));
        qppartes= nmun/npartes;
        for (int j = 0; j < npartes; j++){
        if (j%2==0){
            for (int k = 0; k < qppartes; k++){
            m->W[k+(j*qppartes)][i]=1;}}
        else {
            for (int k = 0; k < qppartes; k++){
                m->W[k+(j*qppartes)][i]=0;}}}}
  
    m->preferencias=(int*)calloc(nmun, sizeof(int));
    return m;}

//Reeds the preference function.
void le_preferecias(modelo* m, int nvar){
    int nmun=pow(2, nvar);
    printf("Tell me, now, the preference function of the model.\n");
    printf("For each world, write its degree on the preference function. Do not use any punctuation or spaces.\n");
    printf("Give degree -1 for implausible worlds. Do not use any negative degree for plausible worlds\n");
    int pref;
    for (int i = 0; i < nmun; i++)
        {printf("What is the degree of the world w%d? The literals that it validates are:\n ", i);
        for (int j = 0; j < nvar; j++){
            if (m->W[i][j])printf("p%d  ", j);
            else printf("~p%d  ", j); 
        }printf("\n");    
        printf("Degree: ");scanf("%d", &pref);
        printf("\n\n");
        m->preferencias[i]=pref;}}

//Deletes a model.
void deleta_modelo(modelo** m, int nmun){
    for (int i = 0; i < nmun; i++)
    {free((*m)->W[i]);}
    free((*m)->W);
    free((*m)->preferencias);
    free(*m);
    *m= NULL;
    
}

//Prints info.
void printa_modelo(modelo m, int nvar){
    int nmun= pow(2,nvar);
    printf("Here is the model.\n");
    printf("It has %d worlds, labeled from 0 to %d.\n", nmun, nmun-1);
    printf("Each world either has a degree or is implausible.\n Furthermore, each world validates some literals:\n\n");
    for (int i = 0; i < nmun; i++)
        {if(m.preferencias[i]<0){
            printf("World w%d (implausible):\n ", i);
            for (int j = 0; j < nvar; j++)
            {if (m.W[i][j])printf("p%d  ", j);
            else printf("~p%d  ", j);} 
            printf("\n\n");
        } else{
            printf("World w%d (of degree %d):\n ", i, m.preferencias[i]);
            for (int j = 0; j < nvar; j++)
            {if (m.W[i][j])printf("p%d  ", j);
            else printf("~p%d  ", j);} 
            printf("\n\n");}}}

//Given a formula, outputs its main connective. Outputs '#' for atoms. 
char operador_prin(char* formula){
    int tamanho=strlen(formula);
    int parenteses_em_aberto=0;
    for(int i=0; i<tamanho; i++){
        switch (formula[i])
        {
        case '~':
            if(parenteses_em_aberto==0){return('~');}
            break;
        case '(':
            parenteses_em_aberto++;
            break;
        case ')':
            parenteses_em_aberto--;
            break;
        case '&':
            if(parenteses_em_aberto==0){return('&');}
            break;
        case 'v':
            if(parenteses_em_aberto==0){return('v');}
            break;
        case '>':
            if(parenteses_em_aberto==0){return('>');}
            break;
        default:
            break;}}
    return '#';}

//Eliminates the outhermost parenthesis of a formula.
void tiraparenteses(char* formula){
    int tamanho=strlen(formula);
    if(formula[0]=='('&&formula[tamanho-1]==')'){
        for(int i=0; i<(tamanho-2); i++){
            formula[i]=formula[i+1];}
        formula[(tamanho-2)]= '\0';
        formula[tamanho-1]='\0';
    } else{printf("Parenthesis related error.\n"); exit(1);}}

//Shows what are the immediate subformula of a negation.
char* subformula(char* formula_neg){
    if(operador_prin(formula_neg)=='~'){
        int tamanho=strlen(formula_neg);
        char* subformula= (char*)calloc(tamanho, sizeof(char));
        for(int i=0; i<tamanho; i++){
            subformula[i]=formula_neg[i+1];}
        if(subformula[0]=='('){
            tiraparenteses(subformula);}
  
        return subformula;
    } else{printf("Error when extracting the subformula of a negation"); exit(1);}}

//Shows what are the immediate subformulas of a formula with a binary connective as the main one.
char** subformulas(char* formula){
    int tamanho= strlen(formula);
    char** subformulas=(char**)calloc(2, sizeof(char*));
    subformulas[0]=(char*)calloc(tamanho, sizeof(char));
    subformulas[1]=(char*)calloc(tamanho, sizeof(char));
  
    int parenteses_em_aberto=0;
    for(int i=0; i<tamanho; i++){
        switch (formula[i]){
        case '(':
            parenteses_em_aberto++;
            break;
        case ')':
            parenteses_em_aberto--;
            break;
        case '&':
            if(parenteses_em_aberto==0){
                for(int j=0; j<i; j++){
                    subformulas[0][j]=formula[j];
                }
                subformulas[0][i]='\0';
                if (subformulas[0][0]=='('){tiraparenteses(subformulas[0]);}
                
                
                for(int k=(i+1); k<(strlen(formula)+1); k++){
                    subformulas[1][k-(i+1)]=formula[k];
                }
                if (subformulas[1][0]=='('){tiraparenteses(subformulas[1]);}
  
                return(subformulas);}
            break;
        case 'v':
            if(parenteses_em_aberto==0){
                for(int j=0; j<i; j++){
                    subformulas[0][j]=formula[j];
                }
                subformulas[0][i]='\0';
                if (subformulas[0][0]=='('){tiraparenteses(subformulas[0]);}
                
                
                for(int k=(i+1); k<strlen(formula); k++){
                    subformulas[1][k-(i+1)]=formula[k];
                }
                subformulas[0][i]='\0';
                if (subformulas[1][0]=='('){tiraparenteses(subformulas[1]);}

                return(subformulas);}
            break;
        case '>':
            if(parenteses_em_aberto==0){
                for(int j=0; j<i; j++){
                    subformulas[0][j]=formula[j];
                }
                subformulas[0][i]='\0';
                if (subformulas[0][0]=='('){tiraparenteses(subformulas[0]);}
                
                for(int k=(i+1); k<(strlen(formula)+1); k++){
                    subformulas[1][k-(i+1)]=formula[k];
                }
                if (subformulas[1][0]=='('){tiraparenteses(subformulas[1]);}
  
                return(subformulas);}
            break;
        default:
            break;}}
    printf("Error when extracting subformulas"); exit(1);}

//Outputs the index of a propositional formula or a world (as an int)
int numerode(char* formula_prop){
    if(formula_prop[0]=='p'||formula_prop[0]=='w'){
        int tamanho = strlen(formula_prop);
        char* copia=(char*)calloc(tamanho+1, sizeof(char));
        strcpy(copia, formula_prop);
        for(int i=0; i<tamanho; i++){
            copia[i]=copia[i+1];}
        int resultado= atoi(copia);
        free(copia);
        return (resultado);}
     else {printf("Error registering worlds or propositional variables."); exit(1);}}

//Recieves an index and outputs the corresponding world as a string.
char* mundode(int indice){
    char* mundo= (char*)calloc(10,sizeof(char));
    mundo[0]='w';
    char* sindice= (char*)calloc(10,sizeof(char));
    sprintf(sindice, "%i", indice);
    int tamanho = strlen(sindice);
    for (int i = 0; i < tamanho; i++){
        mundo[i+1]=sindice[i];}
    return mundo;
}

//Checks the validity of a non modal formula at a world.
bool Validade(char* formula, modelo M, int nvar, char* mundo){
    char* sub;
    char** subs;
    bool valor1, valor2, valor3;
    char operador=operador_prin(formula);
    switch (operador)
    {
    case '#':
        if(numerode(formula)> nvar){printf("Error registering propositional variables."); exit(1);}
        if(numerode(mundo)>pow(2, nvar)){printf("Error registering worlds."); exit(1);}
        return (M.W[numerode(mundo)][numerode(formula)]);
        break;

    case '~':
        sub = subformula(formula);
        valor1 = Validade(sub, M, nvar, mundo);
        return (!valor1) ;
        break;
    case 'v':
        subs= subformulas(formula);
        valor2=Validade(subs[0], M, nvar, mundo);
        valor3=Validade(subs[1], M, nvar, mundo);
        return (valor2 || valor3);
        break;
    case '&':
        subs= subformulas(formula);
        valor2=Validade(subs[0], M, nvar, mundo);
        valor3=Validade(subs[1], M, nvar, mundo);
        return (valor2 && valor3);
        break;
    case '>':
        subs= subformulas(formula);
        valor2=Validade(subs[0], M, nvar, mundo);
        valor3=Validade(subs[1], M, nvar, mundo);
        return ((!valor2)||valor3);
        break;
    
    default:
        break;}
    printf("Error cheching the validity of formulas."); exit(1);}

//Generates the list of the indexes of worlds that validate a given formula.
int* proposicao(char* formula, modelo M, int nmun, int nvar){
    int* prop=(int*)calloc(nmun, sizeof(int));
    char* mundo;
    for (int j = 0; j < nmun; j++){
         mundo= mundode(j);
         if(Validade(formula, M, nvar, mundo))
         {prop[j]=j;}else{prop[j]= -5;}}
    return (prop);}

//Checks the degree of the least plausible worlds that validate a formula.
int maximo_grau_que_valida(char* formula, modelo* M, int nmun, int nvar){
    int* pro= proposicao(formula, *M, nmun, nvar);
    for (int j = 0; j < nmun; j++){
        if(pro[j]!=-5){
        int max=0;
        for (int i = 0; i < nmun; i++){
            if (pro[i]!=-5)if(M->preferencias[pro[i]]>max){
                max=M->preferencias[pro[i]];}} 
        return(max); break;}} 
    printf("Error: no plausible world validates the formula"); exit(1);} 

//The partial step of *0 belief revision itself.
modelo* modelo_revisado(modelo *M, char* formula, int nvar){
    modelo* revisado = cria_e_aloca_modelo(nvar);
    int nmun= pow(2, nvar);
    for (int i = 0; i < nmun; i++){
        if(M->preferencias[i]<0){
        revisado->preferencias[i]=M->preferencias[i];   
        }else if (Validade(formula, *M, nvar, mundode(i)))
        {revisado->preferencias[i]=M->preferencias[i];}
        else {revisado->preferencias[i]=(M->preferencias[i]+1+maximo_grau_que_valida(formula, M, nmun, nvar));}}
    return revisado;}

//Normalization function.
void normaliza(modelo* M, int nmun){
    int min, i;
    for (i = 0; i < nmun; i++){
        if (M->preferencias[i]>-1){min= M->preferencias[i]; break;}}
    for (i = 1; i < nmun; i++){
        if (M->preferencias[i]>-1) if(M->preferencias[i]<min){
            min=M->preferencias[i];}}
    for (i = 0; i < nmun; i++){
        if (M->preferencias[i]>-1)
        {M->preferencias[i]= M->preferencias[i]-min;}}}
    
int main() {
    printf("BELIEF REVISION FUNCTION *0\n\n");
    printf("Firs, tell me how many propositional variables you're taking into accont (only the number):");
    int numero_de_variaveis;
    scanf("%d", &numero_de_variaveis);
    modelo* M = cria_e_aloca_modelo(numero_de_variaveis);
    le_preferecias(M, numero_de_variaveis);
    printa_modelo(*M, numero_de_variaveis);
    char* form= le_e_aloca_formula();
    modelo* rev = modelo_revisado(M, form, numero_de_variaveis);
    normaliza(rev, pow(2,numero_de_variaveis));
    printa_modelo(*rev, numero_de_variaveis);
    deleta_modelo(&M, pow(2,numero_de_variaveis));
    deleta_modelo(&rev, pow(2,numero_de_variaveis));
    free(form);
    return 0;}
