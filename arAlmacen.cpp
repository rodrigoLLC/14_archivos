#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <iomanip>
using namespace std;

int main(){

	string linea, codigo, proveedor;
	string textoMinimo, textoActual, textoPrecio;
	
	int minimo, actual;
	int cantidadPedidos = 0;
	
	double precio, totalExistencias = 0;
	
	ifstream archivo("stock.txt");
	
	if(!archivo){
		cout << "Error al abrir el archivo." << endl;
		return 1;
	}
	
	cout << "CONTROL DE EXISTENCIAS DEL ALMACEN\n\n";
	
	cout << left << setw(12) << "Codigo" << setw(12) << "Minimo" << setw(12) << "Actual" << setw(12) << "Precio" << setw(30) << "Proveedor" << "Estado" << endl;
	
	cout << string(95, '-') << endl;
	
	while(getline(archivo, linea)){
		
		stringstream registro(linea);
		
		getline(registro, codigo, ';');
		getline(registro, textoMinimo, ';');
		getline(registro, textoActual, ';');
		getline(registro, textoPrecio, ';');
		getline(registro, proveedor);
		
		minimo = stoi(textoMinimo);
		actual = stoi(textoActual);
		precio = stod(textoPrecio);
		
		cout << left << setw(12) << codigo << setw(12) << minimo << setw(12) << actual << setw(12) << fixed << setprecision(2) << precio << setw(30) << proveedor;
		
		if(actual < minimo){
			cout << "HACER PEDIDO";
			cantidadPedidos++;
		}
		
		cout << endl;
		
		totalExistencias += actual * precio;
	}
	
	archivo.close();
	
	cout << "\nRESUMEN DEL ALMACEN\n";
	cout << "Articulos que requieren reposicion: " << cantidadPedidos << endl;
	cout << "Valor total de las existencias: S/ " << fixed << setprecision(2) << totalExistencias << endl;
	
	return 0;
}
