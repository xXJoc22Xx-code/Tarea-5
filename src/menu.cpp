#include "menu.hpp"       // Incluye la definición de la clase Menu
#include "converter.hpp"  // Necesario para crear objetos Converter
#include "queue.hpp"      // Necesario para crear las colas
#include <iostream>
#include <string>
#include <limits>         // Necesario para limpiar el buffer de entrada

// Por consistencia con tu estilo, usamos el namespace std
using namespace std;

/**
 * Muestra las opciones del menú en la pantalla.
 */

    

/**
 * Contiene el bucle principal de la aplicación.
 * Muestra el menú y actúa según la opción del usuario.
 */

Menu::Menu() {
    showMenu();
}

void Menu::showMenu(){
    int option;
    
    

     
    do {
        cout << "\n---------------------------------------------" << endl;
        cout << "  CONVERTIDOR DE EXPRESIONES A NOTACION POSFIJA" << endl;
        cout << "---------------------------------------------" << endl;
        cout << "1. Ingresar una expresion para convertir" << endl;
        cout << "2. Salir" << endl;
        cout << "Seleccione una opcion: ";
        cin >> option;
        switch (option) {
            case 1:
            system("cls");
                convert();
                break;
            case 2:
                system("cls");
                cout << "Saliendo del programa. ¡Hasta luego!" << endl;
                enterToContinue();
                break;
            default:
                cout << "Opcion no valida. Por favor, intente de nuevo." << endl;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                enterToContinue();
                break;
        }
    } while (option != 2);
}

void Menu::convert() {
    Converter converter;         
    string infixExpression;       
    Queue<char> infixQueue;

    cout << "\nIngrese la expresion infija (ej: 3 * (A + B) - C): ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, infixExpression);
    for (char c : infixExpression) {
        if (c != ' ') {
            infixQueue.enqueue(c);
        }
    }
    Queue<char> postfixQueue = converter.convertToPostfix(infixQueue);

    cout << "Resultado en notacion posfija: ";
    while (!postfixQueue.isEmpty()) {
        cout << postfixQueue.dequeue();
    }
    cout << "\n" << endl;
    enterToContinue();
}

void Menu::enterToContinue(){

    cout << "Presione [ENTER] para continuar...";
    getchar();
    system("cls");
}