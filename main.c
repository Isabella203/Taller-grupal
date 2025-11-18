#include <stdio.h>
#include "funciones.h"

int main() {
    int stock[4] = {0, 0, 0, 0}; 
    char entrada[100];
    int opcion;
    int opcionValida;
    
    printf("Bienvenido al Sistema de Gestion de Pedidos\n");
    
    do {
        mostrarMenu();
        
        opcionValida = 0;
        while (!opcionValida) {
            fgets(entrada, sizeof(entrada), stdin);
            if (entrada[0] >= '1' && entrada[0] <= '5' && 
                (entrada[1] == '\n' || entrada[1] == '\0')) {
                opcion = entrada[0] - '0';
                opcionValida = 1;
            } else {
                printf("Opcion no valida. Por favor, ingrese un numero del 1 al 5: ");
            }
        }
        
        switch(opcion) {
            case 1:
                registrarRecursos(stock);
                break;
            case 2:
                ingresarPedido(stock);
                break;
            case 3:
                mostrarInformacionProductos();
                break;
            case 4:
                mostrarStock(stock);
                break;
            case 5:
                printf("\n¡Gracias por usar el sistema! Hasta luego.\n");
                break;
        }
        
    } while(opcion != 5);
    
    return 0;
}