#include <stdio.h>
#include "funciones.h"

void mostrarMenu() {
    printf("\n=== SISTEMA DE GESTION DE PEDIDOS ===\n");
    printf("1. Registrar recursos a stock\n");
    printf("2. Ingresar un pedido\n");
    printf("3. Mostrar informacion de productos\n");
    printf("4. Mostrar stock actual\n");
    printf("5. Salir\n");
    printf("Seleccione una opcion: ");
}

int leerNumeroPositivo() {
    char entrada[100];
    int numero;
    int esValido;
    
    do {
        esValido = 1;
        fgets(entrada, sizeof(entrada), stdin);
        int i = 0;
        while (entrada[i] != '\n' && entrada[i] != '\0') {
            if (entrada[i] < '0' || entrada[i] > '9') {
                esValido = 0;
                break;
            }
            i++;
        }
        
        if (esValido) {
            numero = 0;
            i = 0;
            while (entrada[i] != '\n' && entrada[i] != '\0') {
                numero = numero * 10 + (entrada[i] - '0');
                i++;
            }
        } else {
            printf("Error: Ingrese solo numeros positivos: ");
        }
    } while (!esValido);
    
    return numero;
}

void registrarRecursos(int* stock) {
    printf("\n--- REGISTRAR RECURSOS AL STOCK ---\n");
    
    printf("Ingrese la cantidad de procesadores a agregar: ");
    int add_procesadores = leerNumeroPositivo();
    
    printf("Ingrese la cantidad de memorias a agregar: ");
    int add_memorias = leerNumeroPositivo();
    
    printf("Ingrese la cantidad de discos duros a agregar: ");
    int add_discos = leerNumeroPositivo();
    
    printf("Ingrese la cantidad de pantallas a agregar: ");
    int add_pantallas = leerNumeroPositivo();
    
    stock[0] += add_procesadores;
    stock[1] += add_memorias;
    stock[2] += add_discos;
    stock[3] += add_pantallas;
    
    printf("\nRecursos agregados exitosamente!\n");
    printf("Stock actualizado:\n");
    mostrarStock(stock);
}

void mostrarInformacionProductos() {
    printf("\n--- INFORMACION DE PRODUCTOS ---\n");
    
    printf("\nProducto: Computador\n");
    printf("  Procesadores: 12\n");
    printf("  Memorias: 32\n");
    printf("  Discos duros: 2\n");
    printf("  Pantallas: 0\n");
    printf("  Tiempo de fabricacion: 1 hora\n");
    
    printf("\nProducto: Laptop\n");
    printf("  Procesadores: 8\n");
    printf("  Memorias: 16\n");
    printf("  Discos duros: 1\n");
    printf("  Pantallas: 4\n");
    printf("  Tiempo de fabricacion: 1 hora\n");
    
    printf("\nProducto: Celular\n");
    printf("  Procesadores: 4\n");
    printf("  Memorias: 8\n");
    printf("  Discos duros: 1\n");
    printf("  Pantallas: 2\n");
    printf("  Tiempo de fabricacion: 2 horas\n");
}

void ingresarPedido(int* stock) {
    int computadores, laptops, celulares, dias;
    char confirmacion;
    char entrada[100];
    
    printf("\n--- INGRESAR PEDIDO ---\n");
    
    printf("Ingrese la cantidad de Computadores: ");
    computadores = leerNumeroPositivo();
    
    printf("Ingrese la cantidad de Laptops: ");
    laptops = leerNumeroPositivo();
    
    printf("Ingrese la cantidad de Celulares: ");
    celulares = leerNumeroPositivo();
    
    printf("Ingrese el tiempo de entrega (en dias): ");
    dias = leerNumeroPositivo();
    
    if(!verificarRecursos(stock, computadores, laptops, celulares)) {
        printf("\nERROR: No hay suficientes recursos para cumplir con el pedido.\n");
        return;
    }
    
    if(!verificarTiempo(computadores, laptops, celulares, dias)) {
        printf("\nERROR: No es posible cumplir con el tiempo de entrega.\n");
        return;
    }
    
    printf("\nEl pedido es factible!\n");
    
    int procesadores_restantes = stock[0] - (12 * computadores + 8 * laptops + 4 * celulares);
    int memorias_restantes = stock[1] - (32 * computadores + 16 * laptops + 8 * celulares);
    int discos_restantes = stock[2] - (2 * computadores + 1 * laptops + 1 * celulares);
    int pantallas_restantes = stock[3] - (0 * computadores + 4 * laptops + 2 * celulares);
    
    printf("Recursos que quedarian despues del pedido:\n");
    printf("  Procesadores: %d\n", procesadores_restantes);
    printf("  Memorias: %d\n", memorias_restantes);
    printf("  Discos duros: %d\n", discos_restantes);
    printf("  Pantallas: %d\n", pantallas_restantes);
    
    printf("\n¿Desea confirmar el pedido? (s/n): ");
    fgets(entrada, sizeof(entrada), stdin);
    confirmacion = entrada[0];
    
    if(confirmacion == 's' || confirmacion == 'S') {
        stock[0] = procesadores_restantes;
        stock[1] = memorias_restantes;
        stock[2] = discos_restantes;
        stock[3] = pantallas_restantes;
        printf("\nPedido confirmado exitosamente!\n");
    } else {
        printf("\nPedido cancelado.\n");
    }
}

int verificarRecursos(int* stock, int computadores, int laptops, int celulares) {
    int total_procesadores = 12 * computadores + 8 * laptops + 4 * celulares;
    int total_memorias = 32 * computadores + 16 * laptops + 8 * celulares;
    int total_discos = 2 * computadores + 1 * laptops + 1 * celulares;
    int total_pantallas = 0 * computadores + 4 * laptops + 2 * celulares;
    
    int recursos_suficientes = 1;
    
    if(total_procesadores > stock[0]) {
        printf("Faltan %d procesadores\n", total_procesadores - stock[0]);
        recursos_suficientes = 0;
    }
    if(total_memorias > stock[1]) {
        printf("Faltan %d memorias\n", total_memorias - stock[1]);
        recursos_suficientes = 0;
    }
    if(total_discos > stock[2]) {
        printf("Faltan %d discos duros\n", total_discos - stock[2]);
        recursos_suficientes = 0;
    }
    if(total_pantallas > stock[3]) {
        printf("Faltan %d pantallas\n", total_pantallas - stock[3]);
        recursos_suficientes = 0;
    }
    
    return recursos_suficientes;
}

int verificarTiempo(int computadores, int laptops, int celulares, int dias) {
    int total_horas = computadores * 1 + laptops * 1 + celulares * 2;
    int horas_disponibles = dias * 24;
    
    if(total_horas > horas_disponibles) {
        printf("Se necesitan %d horas pero solo hay %d horas disponibles\n", total_horas, horas_disponibles);
        return 0;
    }
    
    return 1;
}

void mostrarStock(int* stock) {
    printf("\n--- STOCK ACTUAL ---\n");
    printf("Procesadores: %d\n", stock[0]);
    printf("Memorias: %d\n", stock[1]);
    printf("Discos duros: %d\n", stock[2]);
    printf("Pantallas: %d\n", stock[3]);
}