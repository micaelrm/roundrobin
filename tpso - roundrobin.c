/*
Universidad Nacional de Luján
Sistemas Operativos
TP: Planificación de CPU, simulación algoritmo Round Robin
6/9/2025

Sosa Mateo 195294
Romero Monteagudo Micael 200834
Roldan Tomás Nahuel 200924
Ocampo  Lucas 189420
Oglialoro Franco 97964
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct terminado {
	int pid;
	double r;
	int ts;
}Terminado;


typedef struct proceso {
    int pid;
    int ts;
}Proceso;


int validacion_natural() {
    int numero;
	while ((scanf("%d", &numero) != 1) || (numero < 0)) {
        printf("\n[ERROR] El numero de elementos de la lista debe ser un entero no negativo: ");
        while(getchar() != '\n');
    }
    return numero;
}

int validacion_entero(char cadena[]) {
	int numero;
	printf("%s", cadena);
    while (scanf("%d", &numero) != 1) {
        printf("\n%s ", cadena);
        while(getchar() != '\n');
    }
    return numero;
}


void cargar_procesos(Proceso **procesos, Terminado **terminados, int *cantPr) {
    int pos = 0;
    int ts = 0;

    printf("[!] Ingrese cantidad de procesos a cargar: ");
	*cantPr = validacion_natural();
	*procesos = malloc(sizeof(Proceso) * (*cantPr));
	*terminados = malloc(sizeof(Terminado) * (*cantPr));
	
	printf("cantidad de procesos a cargar: %d\n", *cantPr);
	for (pos; pos < *cantPr; pos++){
        (*procesos)[pos].pid = pos+1;
        printf("[!] Ingrese tiempo de servicio del proceso %d: ", pos+1);
        ts = validacion_natural();
        (*procesos)[pos].ts = ts;
        (*terminados)[pos].ts = ts;
    }
}

void mostrar_procesos(Proceso **procesos, int cantPr) {
	int pos = 0;
	printf("[!] LISTA DE PROCESOS [!]\n");
	for (pos; pos < cantPr; pos++) 
	{
		printf("PID - TS\n");
		printf("%d     %d\n", (*procesos)[pos].pid, (*procesos)[pos].ts);
	}
}

void cargar_quantum(int *quantum) {
	printf("[!] Ingrese rafaga de CPU: ");
	*quantum = validacion_natural();
	
}

int sumatoria(Proceso **procesos, int cantPr) {
    int sumat = 0;
    int pos = 0;
    for (pos; pos < cantPr; pos++) {
        sumat += (*procesos)[pos].ts; 
    }

    return sumat;
}


void roundrobin(Proceso **procesos, Terminado **terminados, int *quantum, int cantPr) {
	if ((*quantum) <= 0 || cantPr <= 0) { printf("[ERROR] Faltan datos necesarios para realizar la simulacion\n"); }
	else 
	{
		double tr = 0.0;
		double te = 0.0;
		double ti = (double)(*quantum)/4;
		double r = 0.0;
		int pos = 0;
		Proceso pant;
		pant.pid = -1;
		
		printf("\n[!] SIMULACION ROUND ROBIN [!]\n");
		printf("\n[!] Tiempo de interrupcion: %.2f\n", ti);
		printf("\nPID - TS restante - Reloj\n");
		while (sumatoria(procesos, cantPr) > 0) 
		{
			
			for (pos; pos < cantPr; pos++){
				
				if ((*procesos)[pos].ts != 0) {
				
					if ((*procesos)[pos].ts > 0) 
					{
						if((*procesos)[pos].pid != pant.pid && pant.pid == -1) { r = r + ti/2; }		
					}
					if ((*procesos)[pos].ts > (*quantum))
					{
						if((*procesos)[pos].pid != pant.pid) { r = r + ti/2; }
						(*procesos)[pos].ts = (*procesos)[pos].ts - (*quantum);
						r = r + (*quantum);
					}
					else 
					{						
						if((*procesos)[pos].pid != pant.pid) { r = r + ti/2; }
						r = r + (*procesos)[pos].ts;
						(*procesos)[pos].ts = 0;
						
						(*terminados)[pos].pid = (*procesos)[pos].pid;
						(*terminados)[pos].r = r;
					}
					printf("%d     %d             %.2f\n", (*procesos)[pos].pid, (*procesos)[pos].ts, r);
					pant = (*procesos)[pos];
				}
			}
			pos = 0;
		}
		
		printf("\n[!] TR y TE promedio [!]\n");
		printf("\nPID  -  TR  -  TE\n");
		for (pos; pos < cantPr; pos++) {
			te = te + (*terminados)[pos].r - (*terminados)[pos].ts;
			tr = tr + (*terminados)[pos].r;
			printf("%d       %.2f  %.2f\n", (*terminados)[pos].pid, (*terminados)[pos].r, (*terminados)[pos].r - (*terminados)[pos].ts);
		}
		printf("\n[!] Tiempo de espera promedio: %.2f\n", te/cantPr);
		printf("\n[!] Tiempo de retorno promedio: %.2f\n", tr/cantPr);
		
		*quantum = 0;
	}	
}

void menu(Proceso **procesos, Terminado **terminados, int *quantum, int *cantPr){
	int opcion;
	do
	{
		
		printf("-----------------------\n");
		printf("- 0: salir            -\n");
		printf("- 1: cargar procesos  -\n");
		printf("- 2: cargar quantum   -\n");
		printf("- 3: round robin      -\n");
		printf("- 4: mostrar procesos -\n");
		printf("-----------------------\n");
		
		do{ opcion = validacion_entero("[!] Ingrese opcion: "); }
		while (opcion < 0 || opcion > 4 );
		
		switch(opcion)
		{
			case 1:
				cargar_procesos(procesos, terminados, cantPr);
				break;
			case 2:
				cargar_quantum(quantum);
				break;
			case 3:
				roundrobin(procesos, terminados, quantum, *cantPr);
				break;
			case 4:
				mostrar_procesos(procesos, *cantPr);
				break;
		}
			
	} while(opcion != 0);
}


int main() {
	Proceso *procesos = NULL;
	Terminado *terminados = NULL;
	int cantPr = 0, quantum = 0;
	menu(&procesos, &terminados, &quantum, &cantPr);
	free(procesos);
	free(terminados);
    return 0;
}


