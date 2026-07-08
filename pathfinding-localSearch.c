#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct cordinates{
    int X;
    int Y;
    int Peso;
}cordinates;

typedef struct Lista{
    cordinates Cordenada;
    struct Lista* proxima;
}Lista;

void Add_to_Lista(Lista* head, cordinates C1){   
    Lista* Curent = head;
    while(Curent->proxima != NULL){
        Curent = Curent->proxima;
    }
    Curent->proxima = (Lista*) malloc(sizeof(Lista));
    Curent->proxima->Cordenada = C1;
    Curent->proxima->proxima = NULL;
}

void Print_lista(Lista* queue){
    Lista* Q = queue;

    while(Q != NULL){
        printf("(%d,%d - %d) ", Q->Cordenada.X, Q->Cordenada.Y, Q->Cordenada.Peso);
        Q = Q->proxima;
    }
}

void free_lista(Lista* L){//limpa APOS  HEAD
    Lista* aux = L->proxima;
    Lista* next;

    while(aux != NULL){
        next = aux->proxima;
        free(aux);
        aux = next;
    }
    
    L->proxima = NULL;
}

void Print_prio (char* V){
    for(int i=0; i<4; i++){
        if (i == 3){
            printf("%c\n", V[i]);
        }else{
           printf("%c, ", V[i]);
        }
    }
}

int Compare(cordinates A, cordinates B){
    return(A.X == B.X && A.Y == B.Y);
}

int Check_repetition(Lista* Q, cordinates C){
    Lista* Curent = Q;

    while(Curent->proxima != NULL){
        if(Compare(Curent->Cordenada, C)){
            return (1);
        }
        Curent = Curent->proxima;
    }
    return(0);
}

int Check_repetition_full(Lista* Q, cordinates C){
    Lista* Curent = Q;

    while(Curent != NULL){
        if(Compare(Curent->Cordenada, C)){
            return (1);
        }
        Curent = Curent->proxima;
    }
    return(0);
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

int** Gen_X_X_uniform(int n) {
	int** grid = malloc(n * sizeof(int*));
	for(int i=0; i<n; i++)
		grid[i]= malloc(n * sizeof(int));

	for(int i=0; i<n; i++) {
		for(int j=0; j<n; j++) {
			grid[i][j] = 1;
		}
	}
	return(grid);
}

void Print_map(int** map, int size){
    for(int i=0; i<size; i++){
        for(int j=0; j<size; j++){
            if(j==size-1){
            printf("%d\n", map[i][j]);
            }else{
            printf("%d ", map[i][j]);
            }
        }
    }
}

void pathfinding(cordinates from, cordinates to, int** Map, int size, Lista* path, char* V){
    free_lista(path);
    path->Cordenada = from;
    Lista* Aux = path;
    cordinates Next;
    Next = Aux->Cordenada;

    while (!Compare(Aux->Cordenada, to) && !Check_repetition(path, Next)){//check para par a busca
        Next.Peso = 10;
        for(int i=0; i<4; i++){
            switch (V[i]){
            case 'L':
                if(Aux->Cordenada.X < size-1){
                    if(Map[Aux->Cordenada.Y][Aux->Cordenada.X + 1] != 0 && Map[Aux->Cordenada.Y][Aux->Cordenada.X + 1] < Next.Peso){
                        Next.X = Aux->Cordenada.X + 1;
                        Next.Y = Aux->Cordenada.Y;
                       Next.Peso = Map[Aux->Cordenada.Y][Aux->Cordenada.X + 1];
                        if(Check_repetition(path, Next)){
                         Next = Aux->Cordenada;
                         Next.Peso = 10;
                        }
                
                    }
                }
            break;

            case 'O':
                if(Aux->Cordenada.X > 0){
                    if(Map[Aux->Cordenada.Y][Aux->Cordenada.X - 1] != 0 && Map[Aux->Cordenada.Y][Aux->Cordenada.X - 1] < Next.Peso){
                        Next.X = Aux->Cordenada.X - 1;
                        Next.Y = Aux->Cordenada.Y;
                        Next.Peso = Map[Aux->Cordenada.Y][Aux->Cordenada.X - 1];
                        if(Check_repetition(path, Next)){
                            Next = Aux->Cordenada;
                            Next.Peso = 10;
                        }
                    }
                }
                break;

            case 'S':
                if(Aux->Cordenada.Y < size-1){
                    if(Map[Aux->Cordenada.Y + 1][Aux->Cordenada.X] != 0 && Map[Aux->Cordenada.Y + 1][Aux->Cordenada.X] < Next.Peso){
                        Next.X = Aux->Cordenada.X;
                        Next.Y = Aux->Cordenada.Y + 1;
                        Next.Peso = Map[Aux->Cordenada.Y + 1][Aux->Cordenada.X];
                        if(Check_repetition(path, Next)){
                            Next = Aux->Cordenada;
                            Next.Peso = 10;
                        }
                }
            }
            break;

            case 'N':
                if(Aux->Cordenada.Y > 0){
                    if(Map[Aux->Cordenada.Y - 1][Aux->Cordenada.X] != 0 && Map[Aux->Cordenada.Y - 1][Aux->Cordenada.X] < Next.Peso){
                        Next.X = Aux->Cordenada.X;
                        Next.Y = Aux->Cordenada.Y - 1;
                        Next.Peso = Map[Aux->Cordenada.Y - 1][Aux->Cordenada.X];
                        if(Check_repetition(path, Next)){
                            Next = Aux->Cordenada;
                            Next.Peso = 10;
                        }
                }
            }
            break;
            
            }
        }

        Add_to_Lista(path, Next);
        Aux = Aux->proxima;
    }

    Print_lista(path);
    printf("\n-----\n");
    if(!Check_repetition_full(path, to)){
        free_lista(path);
        printf("cleaned\n");
    }
}

void Suffle_prio (char* V){
    int j;
    char aux;

    for(int i=0; i<4; i++){
        j = rand() % 4;

        aux = V[i];
        V[i] = V[j];
        V[j] = aux;
    }

    printf("\n|| newprio ||");
    Print_prio(V);
}

int soma_caminho (Lista* L){
    Lista* aux = L;
    int soma = 0;

    if (aux->proxima == NULL){
        return (-1);
    }

    while (aux != NULL){
        soma = soma + aux->Cordenada.Peso;
        aux = aux->proxima;
    }
    
    
    return (soma);
}



int better_than (Lista* L2, Lista* L1){
    if(L2->proxima == NULL || L1->proxima == NULL)
        return (-1);

    if(soma_caminho(L1) > soma_caminho(L2)){
        free_lista(L2);
        return(0);
    }else{
        Lista* aux = L1;
        L1 = L2;
        L2 = aux;
        free_lista(L2);
        return(1);
    }

} 





int main(void){

    clock_t start = clock();

    int size = 5, count = 0, imp = 0;
    int** GRID = Gen_5_5_grid();
    char* prio = malloc(4 * sizeof(char));
    prio[0] = 'N'; prio[1] = 'S'; prio[2] = 'L'; prio[3] = 'O';
    
    cordinates origem;
    origem.X = 0;
    origem.Y = size-1;
    origem.Peso = GRID[origem.Y][origem.X];
    cordinates destino;
    destino.X = size-1;
    destino.Y = 0;

    Lista* caminho = (Lista*) malloc(sizeof(Lista));
    Lista* vizinho = (Lista*) malloc(sizeof(Lista));

    printf("origem(%d, %d)\ndestino(%d, %d)\n", origem.X, origem.Y, destino.X, destino.Y);
    Print_prio(prio);
    pathfinding(origem, destino, GRID, size, caminho, prio); 
    //Print_map(GRID, 5);
    //Print_lista(caminho);

    while(count < 5){
        Suffle_prio(prio);
        pathfinding(origem, destino, GRID, size, vizinho, prio);
        imp = imp + better_than(vizinho, caminho);
        count++;
    }

    printf("------\nsearchs: %d\timprovements: %d\n", count, imp);
    Print_prio(prio);
    Print_lista(caminho);

    clock_t end = clock();
	double cpu_time = (double)(end - start) / CLOCKS_PER_SEC;
	printf("\nexec_time: %lf s\n", cpu_time);

    return(0);
}

