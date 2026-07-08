#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct cordinates {
	int X;
	int Y;
	int Peso;
} cordinates;

typedef struct Lista {
	cordinates Cordenada;
	struct Lista* proxima;
} Lista;

void Add_to_Lista(Lista* head, cordinates C1);
void Print_lista(Lista* queue);
int Check_repetition(Lista* Q, cordinates C);
int** Gen_5_5_grid();
void Print_map(int** map, int size);
void pathfinding(cordinates from, cordinates to, int** Map, Lista* path, int size);
int Compare(cordinates A, cordinates B);
int** Gen_X_X_uniform(int n);
int** Gen_5_5_grid_weighed();

int main(void) {

	clock_t start = clock();

	int size = 5;
	int** GRID = Gen_5_5_grid();

	cordinates origem;
	origem.X = 0;
	origem.Y = size-1;
	origem.Peso = GRID[origem.Y][origem.X];
	cordinates destino;
	destino.X = size-1;
	destino.Y = 0;

	Lista* caminho = (Lista*) malloc(sizeof(Lista));
	caminho->Cordenada = origem;
	caminho->proxima = NULL;

	pathfinding(origem, destino, GRID, caminho, size);

	Print_map(GRID, size);
	printf("origem(%d, %d)\ndestino(%d, %d)\n", origem.X, origem.Y, destino.X, destino.Y);
	Print_lista(caminho);


	free(GRID);
	free(caminho);

	clock_t end = clock();
	double cpu_time = (double)(end - start) / CLOCKS_PER_SEC;
	printf("\nexec_time: %lf s\n", cpu_time);

	return(0);
}

void Add_to_Lista(Lista* head, cordinates C1) {
	Lista* Curent = head;
	while(Curent->proxima != NULL) {
		Curent = Curent->proxima;
	}
	Curent->proxima = (Lista*) malloc(sizeof(Lista));
	Curent->proxima->Cordenada = C1;
	Curent->proxima->proxima = NULL;
}

void Print_lista(Lista* queue) {
	Lista* Q = queue;

	while(Q != NULL){
        printf("(%d,%d) ", Q->Cordenada.X, Q->Cordenada.Y);
        Q = Q->proxima;
    }
}

int Check_repetition(Lista* Q, cordinates C) {
	Lista* Curent = Q;

	while(Q->proxima != NULL) {
		if(Compare(Q->Cordenada, C)) {
			return (1);
		}
		Q = Q->proxima;
	}
	return(0);
}

int** Gen_5_5_grid() {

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

	for(int i=0; i<5; i++) {
		for(int j=0; j<5; j++) {
			grid[i][j] = mapa[i][j];
		}
	}

	return(grid);
}

int** Gen_5_5_grid_weighed(){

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

void Print_map(int** map, int size) {
	for(int i=0; i<size; i++) {
		for(int j=0; j<size; j++) {
			if(j==size-1) {
				printf("%d\n", map[i][j]);
			} else {
				printf("%d ", map[i][j]);
			}
		}
	}
}

void pathfinding(cordinates from, cordinates to, int** Map, Lista* path, int size){
	Lista* Aux = path;
	cordinates Next;
	Next = Aux->Cordenada;


	while (!Compare(Aux->Cordenada, to) && !Check_repetition(path, Aux->Cordenada)) {
		Next.Peso = 10;
		if(Aux->Cordenada.X < size-1) {
			if(Map[Aux->Cordenada.Y][Aux->Cordenada.X + 1] != 0 && Map[Aux->Cordenada.Y][Aux->Cordenada.X + 1] < Next.Peso) {
				Next.X = Aux->Cordenada.X + 1;
				Next.Y = Aux->Cordenada.Y;
				Next.Peso = Map[Aux->Cordenada.Y][Aux->Cordenada.X + 1];
				if(Check_repetition(path, Next)){
					Next = Aux->Cordenada;
					Next.Peso = 10;
		    	}

			}
		}
		if(Aux->Cordenada.X > 0) {
			if(Map[Aux->Cordenada.Y][Aux->Cordenada.X - 1] != 0 && Map[Aux->Cordenada.Y][Aux->Cordenada.X - 1] < Next.Peso) {
				Next.X = Aux->Cordenada.X - 1;
				Next.Y = Aux->Cordenada.Y;
				Next.Peso = Map[Aux->Cordenada.Y][Aux->Cordenada.X - 1];
				if(Check_repetition(path, Next)){
					Next = Aux->Cordenada;
					Next.Peso=10;
				}
			}
		}
		if(Aux->Cordenada.Y < size-1) {
			if(Map[Aux->Cordenada.Y + 1][Aux->Cordenada.X] != 0 && Map[Aux->Cordenada.Y + 1][Aux->Cordenada.X] < Next.Peso) {
				Next.X = Aux->Cordenada.X;
				Next.Y = Aux->Cordenada.Y + 1;
				Next.Peso = Map[Aux->Cordenada.Y + 1][Aux->Cordenada.X];
				if(Check_repetition(path, Next)){
					Next = Aux->Cordenada;
					Next.Peso=10;
				}
			}
		}
		if(Aux->Cordenada.Y > 0) {
			if(Map[Aux->Cordenada.Y - 1][Aux->Cordenada.X] != 0 && Map[Aux->Cordenada.Y - 1][Aux->Cordenada.X] < Next.Peso) {
				Next.X = Aux->Cordenada.X;
				Next.Y = Aux->Cordenada.Y - 1;
				Next.Peso = Map[Aux->Cordenada.Y - 1][Aux->Cordenada.X];
				if(Check_repetition(path, Next)){
					Next = Aux->Cordenada;
					Next.Peso=10;
				}
			}
		}
		Add_to_Lista(path, Next);
		Aux = Aux->proxima;
	}
}

int Compare(cordinates A, cordinates B) {
	return(A.X == B.X && A.Y == B.Y);
}