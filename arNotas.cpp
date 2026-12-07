#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <iomanip>
using namespace std;

int main(){

	string linea, codigo, nombre;
	string textoCiclo, textoNota;
	
	int ciclo, nota;
	int cantidad[11] = {0};
	int suma[11] = {0};
	
	int aprobados = 0;
	int desaprobados = 0;
	int notaMayor = -1;
	int totalEstudiantes = 0;
	
	double sumaGeneral = 0;
	double promedio;
	
	ifstream archivo("notas.txt");
	
	if(!archivo){
		cout << "Error al abrir el archivo." << endl;
		return 1;
	}
	
	while(getline(archivo, linea)){
		
		stringstream registro(linea);
		
		getline(registro, codigo, ';');
		getline(registro, nombre, ';');
		getline(registro, textoCiclo, ';');
		getline(registro, textoNota);
		
		ciclo = stoi(textoCiclo);
		nota = stoi(textoNota);
		
		cantidad[ciclo]++;
		suma[ciclo] += nota;
		
		if(nota > notaMayor){
			notaMayor = nota;
		}
		
		if(nota >= 11){
			aprobados++;
		}
		else{
			desaprobados++;
		}
		
		sumaGeneral += nota;
		totalEstudiantes++;
	}
	
	archivo.close();
	
	cout << "NOTA MAS ALTA: " << notaMayor << endl;
	cout << "\nESTUDIANTE(S) CON LA NOTA MAS ALTA" << endl;
	
	ifstream archivo2("notas.txt");
	
	while(getline(archivo2, linea)){
		
		stringstream registro(linea);
		
		getline(registro, codigo, ';');
		getline(registro, nombre, ';');
		getline(registro, textoCiclo, ';');
		getline(registro, textoNota);
		
		nota = stoi(textoNota);
		
		if(nota == notaMayor){
			cout << "Codigo: " << codigo << endl;
			cout << "Nombre: " << nombre << endl;
			cout << "Nota: " << nota << endl;
		}
	}
	
	archivo2.close();
	
	cout << "\nRESULTADOS POR CICLO" << endl;
	
	for(int i = 1; i <= 10; i++){
		
		cout << "\nCiclo " << i << endl;
		
		if(cantidad[i] > 0){
			
			promedio = (double)suma[i] / cantidad[i];
			
			cout << "Cantidad de estudiantes: " << cantidad[i] << endl;
			cout << "Promedio: " << fixed << setprecision(2) << promedio << endl;
		}
		else{
			cout << "No existen datos." << endl;
		}
	}
	
	cout << "\nPROMEDIO GENERAL DE LA ESCUELA" << endl;
	
	if(totalEstudiantes > 0){
		promedio = sumaGeneral / totalEstudiantes;
		cout << "Promedio general: " << fixed << setprecision(2) << promedio << endl;
	}
	
	cout << "\nRESULTADO GENERAL" << endl;
	cout << "Estudiantes aprobados: " << aprobados << endl;
	cout << "Estudiantes desaprobados: " << desaprobados << endl;
	
	return 0;
}

