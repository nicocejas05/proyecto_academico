#include <stdio.h>
#include <string.h>

#define LUGARES 10

/* Prototipos de funciones */
void menu();
float calcularTarifa(int tipo, int horas);

int main() {
	/* Datos de los vehículos */
	char patente[LUGARES][10];
	int tipo[LUGARES];
	int horas[LUGARES];
	float pago[LUGARES] = {0};

	/* Indica si una plaza está ocupada */
	int ocupado[LUGARES] = {0};

	/* Variables auxiliares */
	int opcion;
	int i;
	int lugarLibre;
	int libres;

	do {
		menu();
		scanf("%d", &opcion);

		switch(opcion) {
				/* Ingresar un vehículo */
			case 1:

				lugarLibre = -1;

				/* Buscar una plaza libre */
				for(i = 0; i < LUGARES; i++) {
					if(ocupado[i] == 0) {
						lugarLibre = i;
						break;
					}
				}

				/* Verificar si hay espacio */
				if(lugarLibre == -1) {
					printf("\nNo hay lugares disponibles.\n");
					break;
				}

				/* Pedir datos del vehículo */
				printf("\nIngrese la patente: ");
				scanf("%s", patente[lugarLibre]);

				/* Validar tipo de vehículo */
				do {
					printf("\nTipo de vehiculo:\n");
					printf("1 - Auto\n");
					printf("2 - Moto\n");
					printf("3 - Camioneta\n");
					printf("Opcion: ");
					scanf("%d", &tipo[lugarLibre]);

				} while(tipo[lugarLibre] < 1 || tipo[lugarLibre] > 3);

				/* Validar horas */
				do {
					printf("Horas de permanencia: ");
					scanf("%d", &horas[lugarLibre]);

				} while(horas[lugarLibre] <= 0);

				/* Calcular importe */
				pago[lugarLibre] =
				    calcularTarifa(tipo[lugarLibre],
				                   horas[lugarLibre]);

				/* Marcar lugar ocupado */
				ocupado[lugarLibre] = 1;

				printf("\nVehiculo registrado correctamente.\n");
				printf("Importe a pagar: $%.2f\n",
				       pago[lugarLibre]);

				break;

				/* Mostrar vehículos */
			case 2:

				printf("\n=== VEHICULOS REGISTRADOS ===\n");

				for(i = 0; i < LUGARES; i++) {
					if(ocupado[i] == 1) {
						printf("\nPatente: %s\n",
						       patente[i]);

						if(tipo[i] == 1) {
							printf("Tipo: Auto\n");
						} else if(tipo[i] == 2) {
							printf("Tipo: Moto\n");
						} else {
							printf("Tipo: Camioneta\n");
						}

						printf("Horas: %d\n", horas[i]);
						printf("Total: $%.2f\n", pago[i]);
					}
				}

				break;

				/* Mostrar plazas disponibles */
			case 3:

				libres = 0;

				for(i = 0; i < LUGARES; i++) {
					if(ocupado[i] == 0) {
						libres++;
					}
				}

				printf("\nLugares disponibles: %d\n",
				       libres);

				break;

				/* Salir */
			case 0:

				printf("\nPrograma finalizado.\n");

				break;

			default:

				printf("\nOpcion incorrecta.\n");
		}

	} while(opcion != 0);

	return 0;
}

/* Calcula el importe según el tipo de vehículo */
float calcularTarifa(int tipo, int horas) {
	if(tipo == 1) {
		return horas * 500;
	}

	if(tipo == 2) {
		return horas * 300;
	}

	if(tipo == 3) {
		return horas * 700;
	}

	return 0;
}

/* Muestra el menú principal */
void menu() {
	printf("\n========================");
	printf("\n   ESTACIONAMIENTO");
	printf("\n========================");
	printf("\n1 - Ingresar vehiculo");
	printf("\n2 - Mostrar vehiculos");
	printf("\n3 - Ver lugares libres");
	printf("\n0 - Salir");
	printf("\nOpcion: ");
}
