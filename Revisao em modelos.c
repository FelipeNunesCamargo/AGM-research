#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>


//define o tipo: valores de verdade.
#ifndef bool 
typedef enum _bool {
  false, true
} bool;
#endif

//define a estrutura: modelo com funcao de prefencias.
typedef struct {
    bool** W;
    int* preferencias;
} modelo;

//formulas serao recebidas eliminando apenas os paresteses mais externos e sem barras de espaco
//formulas atomicas serao do tipo pn (ex: p0, p1, p97 etc.). As moleculares serao formadas pelos operadores de negacao: '~x', conjuncao: '(x&y)', disjuncao: '(xvy)' e implicacao: '(x>y)'. 


//Registra a formula a ser revisada.
char* le_e_aloca_formula(){
    char* formula = (char*)calloc(100, sizeof(char));
    printf("Escreva a formula a ser acatada.\n Omita os parenteses externos e apenas eles.\n Use '~','&','v','>' para os operadores proposicionais.\nNao use barra de espaco ou ponto final em nenhum momento.\n");
    printf("Formula: ");scanf("%99s", formula); 
    return formula;
}


//Eleva um numero a outro
double pow(double base, double expoente){
    int saida = 1;
    for (int i=0; i<expoente; i++){
    saida = saida*base;
    }
    return saida;
}

//Cria um modelo e atribui aos mundos as respectivas valoracoes.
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

//Registra qual e a funcao de preferencia em um modelo.
void le_preferecias(modelo* m, int nvar){
    int nmun=pow(2, nvar);
    printf("Agora me informe a funcao de preferencias do seu modelo.\n");
    printf("Para cada mundo, me diga qual o grau dele na funcao de preferencias. Novamente, nao coloque ponto final nem barra de espaco.\n");
    printf("De o grau -1 para modelos implausiveis. Nao de graus negativos para modelos plausiveis\n");
    int pref;
    for (int i = 0; i < nmun; i++)
        {printf("Qual o grau do mundo w%d? Os literais correspondentes sao:\n ", i);
        for (int j = 0; j < nvar; j++){
            if (m->W[i][j])printf("p%d  ", j);
            else printf("~p%d  ", j); 
        }printf("\n");    
        printf("Grau: ");scanf("%d", &pref);
        printf("\n\n");
        m->preferencias[i]=pref;}}

//Deleta um modelo.
void deleta_modelo(modelo** m, int nmun){
    for (int i = 0; i < nmun; i++)
    {free((*m)->W[i]);}
    free((*m)->W);
    free((*m)->preferencias);
    free(*m);
    *m= NULL;
    
}

//Imprime as informacoes do modelo para o usuario.
void printa_modelo(modelo m, int nvar){
    int nmun= pow(2,nvar);
    printf("Aqui esta o seu modelo.\n");
    printf("O modelo tem %d mundos, enumerados de 0 ate %d.\n", nmun, nmun-1);
    printf("Cada um dos mundos dele tem um grau ou e implausivel.\n Alem disso, em cada mundo alguns literais sao veradadeiros:\n\n");
    for (int i = 0; i < nmun; i++)
        {if(m.preferencias[i]<0){
            printf("Mundo w%d (implausivel):\n ", i);
            for (int j = 0; j < nvar; j++)
            {if (m.W[i][j])printf("p%d  ", j);
            else printf("~p%d  ", j);} 
            printf("\n\n");
        } else{
            printf("Em w%d (de grau %d):\n ", i, m.preferencias[i]);
            for (int j = 0; j < nvar; j++)
            {if (m.W[i][j])printf("p%d  ", j);
            else printf("~p%d  ", j);} 
            printf("\n\n");}}}

//Dada uma formula, diz qual o operador principal. Devolve '#' para formulas atomicas. 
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

//Elimina os parenteses mais externos de uma formula.
void tiraparenteses(char* formula){
    int tamanho=strlen(formula);
    if(formula[0]=='('&&formula[tamanho-1]==')'){
        for(int i=0; i<(tamanho-2); i++){
            formula[i]=formula[i+1];}
        formula[(tamanho-2)]= '\0';
        formula[tamanho-1]='\0';
    } else{printf("Erro envolvendo parenteses.\n"); exit(1);}}

//Calcula subformula imediata de uma formula cujo operador principal e a negacao.
char* subformula(char* formula_neg){
    if(operador_prin(formula_neg)=='~'){
        int tamanho=strlen(formula_neg);
        char* subformula= (char*)calloc(tamanho, sizeof(char));
        for(int i=0; i<tamanho; i++){
            subformula[i]=formula_neg[i+1];}
        if(subformula[0]=='('){
            tiraparenteses(subformula);}
  
        return subformula;
    } else{printf("Erro na extracao da subformula de uma negacao"); exit(1);}}

//Calcula as duas subformulas imediatas de uma formula mulecular cujo operador princial nao e a negacao.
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
    printf("Erro na extracao de subformulas"); exit(1);}

//Recebe uma formula proposicional ou mundo e devolve o indice dela/dele no formato int.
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
     else {printf("Erro na no registro de mundos ou variaveis proposicionais."); exit(1);}}

//Recebe um indice e devolve a string wINDICE, que corresponde ao mundo que tem aquele indice.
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

//Verifica se uma formula nao modal e validada por um mundo de um modelo.
bool Validade(char* formula, modelo M, int nvar, char* mundo){
    char* sub;
    char** subs;
    bool valor1, valor2, valor3;
    char operador=operador_prin(formula);
    switch (operador)
    {
    case '#':
        if(numerode(formula)> nvar){printf("Erro no registro das variaveis proposicionais."); exit(1);}
        if(numerode(mundo)>pow(2, nvar)){printf("Erro no registro de mundos."); exit(1);}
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
    printf("Erro na verificacao da verdade de formulas."); exit(1);}

//Gera uma lista com os indices dos mundos que validam uma formula em um modelo.
int* proposicao(char* formula, modelo M, int nmun, int nvar){
    int* prop=(int*)calloc(nmun, sizeof(int));
    char* mundo;
    for (int j = 0; j < nmun; j++){
         mundo= mundode(j);
         if(Validade(formula, M, nvar, mundo))
         {prop[j]=j;}else{prop[j]= -5;}}
    return (prop);}

//Verifica qual e o grau do mundo menos plausivel que valida uma fomula dentro de um modelo.
int maximo_grau_que_valida(char* formula, modelo* M, int nmun, int nvar){
    int* pro= proposicao(formula, *M, nmun, nvar);
    for (int j = 0; j < nmun; j++){
        if(pro[j]!=-5){
        int max=0;
        for (int i = 0; i < nmun; i++){
            if (pro[i]!=-5)if(M->preferencias[pro[i]]>max){
                max=M->preferencias[pro[i]];}} 
        return(max); break;}} 
    printf("Erro: nenhum mundo plausivel valida a formula"); exit(1);} 

//Revisa um modelo por uma formula e devolve o modelo revisado.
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

//Normaliza um modelo, fazendo com que o grau minimo na funcao de preferencias seja 0.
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
    printf("REVISOR DE MODELOS\n\nVamos calcular qual o modelo obtido revisando uma formula em um modelo dado.\n");
    printf("Para isso, me informe quantas variaveis proposicionais quer que os modelos tenham (isira apenas o numero, sem barra de espaco ou ponto final):");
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
