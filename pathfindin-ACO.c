#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

float alpha = 0.5; //peso da logica
float beta = 0.5;  // epso do feromonio

float phi = 0.3; // taxa de evaporação
float QQ = 5.0; // constante de escala

int size = 5; //tamanho da matriz

typedef struct cordinates{
    int x;
    int y;
    int peso;
}cordinates;

int Compare(cordinates A, cordinates B){
    return(A.x == B.x && A.y == B.y);
}

typedef struct Lista{
    cordinates cordenada;
    struct Lista* next;
}Lista;

void Add_to_lista (Lista* head, cordinates C1){
    Lista* Aux = head;

    while(Aux->next != NULL){
        Aux = Aux->next;
    }

    Aux->next = (Lista*) malloc(sizeof(Lista));
    Aux->next->cordenada = C1;
    Aux->next->next = NULL;
}

void Print_lista (Lista* head){
    Lista* Aux = head;

    while(Aux != NULL){
        printf("[%d, %d - %d]", Aux->cordenada.x, Aux->cordenada.y, Aux->cordenada.peso);
        Aux = Aux->next;
    }
}

int Check_repetition (Lista* head, cordinates Cord){
    Lista* Aux = head;

    while(Aux != NULL){
        if(Compare(Aux->cordenada, Cord)){
            return (1);
        }
        Aux = Aux->next;
    }
    return(0);
}

void Clear_lista(Lista* head){
    Lista* Aux = head->next;
    Lista* hold;

    while( Aux != NULL){
        hold = Aux->next;
        free(Aux);
        Aux = hold;
    }
    head->next = NULL;
}

void Copy_lista(Lista* origem, Lista* destino){
    Lista* aux = origem;

    Clear_lista(destino);

    destino->cordenada = origem->cordenada;
    destino->next = NULL;

    aux = origem->next;

    while(aux != NULL){
        Add_to_lista(destino, aux->cordenada);
        aux = aux->next;
    }
}

int soma_caminho (Lista* head){
    int sum = 0;
    Lista* Aux = head;

    while(Aux != NULL){
        sum = sum + Aux->cordenada.peso;
        Aux = Aux->next;
    }
    return(sum);
}

int better_than (Lista* L1, Lista* L2){
    if(soma_caminho(L1) > soma_caminho(L2)){
        return(0);
    }else{
        Copy_lista(L1, L2);
        return(1);
    }

}

int** Gen_X_X_uniform() {
	int** grid = malloc(size * sizeof(int*));
	for(int i=0; i<size; i++)
		grid[i]= malloc(size * sizeof(int));

	for(int i=0; i<size; i++) {
		for(int j=0; j<size; j++) {
			grid[i][j] = 1;
		}
	}
	return(grid);
}

int** Gen_5_5_grid(){ //nunca esqueca, matriz em C é Matriz[Y][X]

    int** grid = malloc(5 * sizeof(int*));
    for(int i=0; i<5; i++)
        grid[i]= malloc(5 * sizeof(int));

    int mapa[5][5] = {
        {1, 1, 1, 0, 1},
		{1, 0, 1, 1, 1},
		{1, 1, 0, 0, 1},
		{1, 1, 1, 1, 1},
		{1, 1, 1, 0, 1}       
    };

    for(int i=0; i<5; i++){
        for(int j=0; j<5; j++){
            grid[i][j] = mapa[i][j];
        }
    }
        
    return(grid);
}

int** Gen_5_5_grid_weighed() {

	int** grid = malloc(5 * sizeof(int*));
	for(int i=0; i<5; i++)
		grid[i]= malloc(5 * sizeof(int));

	int mapa[5][5] = {
		{1, 1, 1, 0, 1},
		{1, 0, 1, 2, 1},
		{1, 1, 2, 0, 0},
		{2, 1, 1, 0, 1},
		{1, 1, 1, 1, 1}
	};

	for(int i=0; i<5; i++) {
		for(int j=0; j<5; j++) {
			grid[i][j] = mapa[i][j];
		}
	}

	return(grid);
}

//-----------------------------// vetor posibilidades //------------------------------------------------------- // 

cordinates* Cria_V_cand(){
    cordinates* vector = (cordinates*)malloc(sizeof(cordinates)*4);
    return(vector);
}


void Print_V_cand(cordinates* V){
    for(int i=0; i<4; i++){
        printf("v[%d] x=%d, y=%d, peso=%d\n", i, V[i].x, V[i].y, V[i].peso);
    }
}

float* Cria_V_prob(){
    float* vector = (float*)malloc(sizeof(float)*4);
    return(vector);
}

void Print_V_prob(float* P){
    for(int i=0;i<4; i++){
        printf("p[%d]= %f\n", i, P[i]);
    }
}

int Check_empty_C(cordinates C){
    if(C.peso == -1)
        return(1);
    else  
        return(0);
}

void Add_V_cand(cordinates* V, cordinates C){
    //printf("NEXT = [%d, %d - %d]\n", C.x, C.y, C.peso);
    for(int i=0; i<4; i++){
        if(Check_empty_C(V[i])){
            V[i].x = C.x;
            V[i].y = C.y;
            V[i].peso = C.peso;
            i = 5;
        }
    }
    //Print_V_cand(V);
}

void Clear_V_cand(cordinates* V){
    for (int i=0; i<4; i++){
        V[i].x = 0;
        V[i].y = 0;
        V[i].peso = -1;
    }
    //Print_V_cand(V);
}

int Check_empty_V(cordinates* V){
    int sum=0;
    for(int i=0; i<4; i++){
        if(Check_empty_C(V[i])){
            sum++;
        }
    }

    if(sum<4)
        return(0);
    else
        return(1);
}

void calc_probabilidade(int** MAP, float** FER, cordinates* cand, float* prob){
    float sum = 0;

    for (int i=0; i<4; i++){
        
        if(!Check_empty_C(cand[i])){
            int x = cand[i].x, y = cand[i].y;
            sum = sum + pow((1.0/MAP[y][x]), beta) + pow(FER[y][x], alpha);
        }
    }

    for(int i=0; i<4; i++){
        if(!Check_empty_C(cand[i])){
            int x = cand[i].x, y = cand[i].y;
            if(i==0)
                prob[i] = (pow((1.0/MAP[y][x]), beta) + pow(FER[y][x], alpha))/sum;
            else
                prob[i] = prob[i-1] + (pow((1.0/MAP[y][x]), beta) + pow(FER[y][x], alpha))/sum;
        }
    }
    //Print_V_prob(prob);
}

float** Gen_feromonio_grid(){
    float** fer = malloc(size * sizeof(float*));
    for(int i=0; i<size; i++)
        fer[i] = malloc(size * sizeof(float));

    for(int i=0; i<size; i++){
        for(int j=0; j<size; j++){
            fer[i][j] = 0;
        }
    }
        
    return(fer);
}

void Print_feromonios(float** FER){
    for(int i=0; i<size; i++){
        for(int j=0; j<size; j++){
            if(j == size-1){
                printf(" %6.3f\n", FER[i][j]);
            }else{
                printf(" %6.3f", FER[i][j]);
            }
        }
    }
}

int Are_we_there_yet(Lista* head, cordinates destino){
    if(Check_repetition(head, destino)){
        return(1);
    }
    return(0);
}

void fetch_next(int** MAP, Lista* head, cordinates* VEC){
    Lista* Aux = head;
    cordinates Next;

    while(Aux->next != NULL){
        Aux = Aux->next;
    }

    int x = Aux->cordenada.x;
    int y = Aux->cordenada.y;

    if(y<size-1){
        if(MAP[y+1][x] > 0){
            Next.x = x;
            Next.y = y+1;
            Next.peso = MAP[y+1][x];
            if(!Check_repetition(head, Next)){
                Add_V_cand(VEC, Next);
            }
        }
    }

    if(y>0){
        if(MAP[y-1][x] > 0){
            Next.x = x;
            Next.y = y-1;
            Next.peso = MAP[y-1][x];
            if(!Check_repetition(head, Next)){
                Add_V_cand(VEC, Next);
            }
        }
    }

    if(x<size-1){
        if(MAP[y][x+1] > 0){
            Next.x = x+1;
            Next.y = y;
            Next.peso = MAP[y][x+1];
            if(!Check_repetition(head, Next)){
                Add_V_cand(VEC, Next);
            }
        }
    }

    if(x>0){
        if(MAP[y][x-1] > 0){
            Next.x = x-1;
            Next.y = y;
            Next.peso = MAP[y][x-1];
            if(!Check_repetition(head, Next)){
                Add_V_cand(VEC, Next);
            }
        }
    }
}

cordinates Next_step(cordinates* Cand, float* Prob){
    float random = (float)rand()/RAND_MAX;
    //printf("rand = %f\n", random);

    for(int i=0; i<4; i++){
        if(random<Prob[i]){
            //printf("cordenada escolhida [%d, %d | %d]\n", Cand[i].x, Cand[i].y, Cand[i].peso);
            return(Cand[i]);
        }
    }
}

void Evapora_feromonio(float** FER){
    for(int i=0; i<size; i++){
        for(int j=0; j<size; j++){
            FER[i][j] = FER[i][j]*(1.0-phi);
        }
    }
}

void Deposito_feromonio(float** FER, Lista* head){
    int Lk = soma_caminho(head);
    int x, y;
    Lista* Aux = head;

    while(Aux != NULL){
        x = Aux->cordenada.x;
        y = Aux->cordenada.y;

        FER[y][x] = FER[y][x] + QQ/Lk;
        Aux = Aux->next;
    }
}

void atualiza_feromonio(float** FER_0, float** FER_1){
    for(int i=0; i<size; i++){
        for(int j=0; j<size; j++){
            FER_0[i][j] = FER_1[i][j];
        }
    }
}


int main(void){

    clock_t start = clock();

    Lista* caminho = (Lista*) malloc(sizeof(Lista));
    caminho->next = NULL;
    Lista* melhor_caminho = (Lista*) malloc(sizeof(Lista));
    melhor_caminho->next = NULL;

    cordinates* candidatos = Cria_V_cand();
    float* probabilidades = Cria_V_prob();
    
    int** mapa = Gen_5_5_grid_weighed();
    float** feromonios = Gen_feromonio_grid();
    float** feromonio_t = Gen_feromonio_grid();

    cordinates from, to;
    from.x = 0;
    from.y = size-1;
    from.peso = mapa[from.y][from.x];
    to.x = size-1;
    to.y = 0;
    to.peso = mapa[to.y][to.x];

    int n_melhora=0, repeticao=15, tempo=0, formigas=4, dead_end = 0;

    caminho->cordenada = from;
    melhor_caminho->cordenada.peso = size*size;

    while(n_melhora < 25 && repeticao > 0){
        for(int i=0; i<formigas; i++){
            dead_end = 0;
            while(!Are_we_there_yet(caminho, to) && !dead_end){
                Clear_V_cand(candidatos);
                fetch_next(mapa, caminho, candidatos);

                if(Check_empty_V(candidatos)){
                    dead_end = 1;
                    printf("\na formiga %d caiu num beco sem saida no tempo %d\n", i+1 , tempo);
                    Print_lista(caminho);
                }else{
                    calc_probabilidade(mapa, feromonios, candidatos, probabilidades);
                    Add_to_lista(caminho, Next_step(candidatos, probabilidades));
                }

                if(Are_we_there_yet(caminho, to)){
                    if(better_than(caminho, melhor_caminho)){
                        n_melhora = -1;
                        printf("\na formiga %d encontrou um melhor caminho no tempo %d\n", i+1, tempo);
                        Print_lista(caminho);
                    }else{
                        printf("\na formiga %d encontrou um caminho valido no tempo %d\n", i+1, tempo);
                        Print_lista(caminho);
                    }
                }
            }

            if(Are_we_there_yet(caminho,to)){
                Deposito_feromonio(feromonio_t, caminho);
            }
            
            Clear_lista(caminho);
        }

        Evapora_feromonio(feromonio_t);
        atualiza_feromonio(feromonios, feromonio_t);
        printf("\n\ntabela de feromonios para o tempo %d:\n", tempo+1);
        Print_feromonios(feromonios);

        Clear_lista(caminho);

        repeticao --;
        n_melhora ++;
        tempo++;
    }

    printf("\n\na melhor rota foi\n");
    Print_lista(melhor_caminho);
    printf(" ||> total = %d", soma_caminho(melhor_caminho));

    clock_t end = clock();
	double cpu_time = (double)(end - start) / CLOCKS_PER_SEC;
	printf("\nexec_time: %lf s\n", cpu_time);

    return(0);
}