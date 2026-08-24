//Deber 1 
/*Desarrolle en C++ un programa que registre informacion de vehiculos usando un arreglo estatico,
al menos dos tipos primitivos,una clase instanciacion de objetos,herencia y polimorfismo.
Explique en comentarios de donde aplico cada concepto */
#include<iostream>
#include <cstring>
/*-------------------- VEHICULO --------------------*/
// Uso el concepto de Herencia donde Vehiculo es la clase padre de donde se va a heredar
class Vehiculo {
	private :
		// Uso 4 variables primitivas
		double precio;
		int nroLlantas;
		int AnioDeSalida;
		double capacidad;
		// placa y marca no son primitivas
		char placa[10];
		char marca[20];
	protected :
		Vehiculo(double precio, int nroLlantas, int aAnioDeSalida, double capacidad, const char placa[10], const char marca[20]);
	public :
		//Aplico Polimorfismo ya que cada Vehiculo paga diferentes precios y se calculan de manera distinta
		//Entonces cada calcularImpuesto se calcula diferente
		virtual ~Vehiculo();
		double getPrecio() const;
		virtual double calcularImpuesto() = 0;
};

Vehiculo::~Vehiculo() {
}

double Vehiculo::getPrecio() const {
    return precio;
}

//Genero el constructor de Vehiculo
Vehiculo::Vehiculo(double precio, int nroLlantas, int aAnioDeSalida, double capacidad, const char placa[10], const char marca[20])
    : precio(precio), nroLlantas(nroLlantas), AnioDeSalida(aAnioDeSalida), capacidad(capacidad)
{
    strcpy(this->placa, placa);
    strcpy(this->marca, marca);
}

/*-------------------- CARRO --------------------*/
// La clase Carro hereda de Vehiculo
class Carro : public Vehiculo {
    public :
        Carro(double precio, int nroLlantas, int aAnioDeSalida, double capacidad, const char placa[10], const char marca[20]);
        double calcularImpuesto();
};

//Genero el constructor de Carro
Carro::Carro(double precio, int nroLlantas, int aAnioDeSalida, double capacidad, const char placa[10], const char marca[20])
    : Vehiculo(precio, nroLlantas, aAnioDeSalida, capacidad, placa, marca)
	{
	}

// Demuestro polimorfismo ya que el Carro paga 1% de impuesto
double Carro::calcularImpuesto(){
    return getPrecio() * 0.01;
}

/*-------------------- MOTO --------------------*/
// La clase Moto hereda de Vehiculo
class Moto : public Vehiculo {
    public :
        Moto(double precio, int nroLlantas, int aAnioDeSalida, double capacidad, const char placa[10], const char marca[20]);
        double calcularImpuesto();
};

//Genero el constructor de Moto
Moto::Moto(double precio, int nroLlantas, int aAnioDeSalida, double capacidad, const char placa[10], const char marca[20])
    : Vehiculo(precio, nroLlantas, aAnioDeSalida, capacidad, placa, marca)
	{
	}

// Demuestro polimorfismo ya que la moto no paga nada
double Moto::calcularImpuesto(){
    return 0.00;
}

/*-------------------- CAMION --------------------*/
// La clase Camion hereda de Vehiculo
class Camion : public Vehiculo {
    public :
        Camion(double precio, int nroLlantas, int aAnioDeSalida, double capacidad, const char placa[10], const char marca[20]);
        double calcularImpuesto();
};

//Genero el constructor de Camion
Camion::Camion(double precio, int nroLlantas, int aAnioDeSalida, double capacidad, const char placa[10], const char marca[20])
    : Vehiculo(precio, nroLlantas, aAnioDeSalida, capacidad, placa, marca)
	{
	}

// Demuestro polimorfismo ya que el Camion paga 3% de impuesto
double Camion::calcularImpuesto(){
    return getPrecio() * 0.03;
}

/*-------------------- BUS --------------------*/
// La clase Bus hereda de Vehiculo
class Bus : public Vehiculo {
    public :
        Bus(double precio, int nroLlantas, int aAnioDeSalida, double capacidad, const char placa[10], const char marca[20]);
        double calcularImpuesto();
};

//Genero el constructor de Bus
Bus::Bus(double precio, int nroLlantas, int aAnioDeSalida, double capacidad, const char placa[10], const char marca[20])
    : Vehiculo(precio, nroLlantas, aAnioDeSalida, capacidad, placa, marca)
	{
	}

// Demuestro polimorfismo ya que el Bus paga 4% de impuesto
double Bus::calcularImpuesto(){
    return getPrecio() * 0.04;
}

class GestorVehiculos {
    private:
        Vehiculo* vehiculos[10];   // Demuestro un Vector de tamaño estatico
        int tope;
        int capacidadMaxima;
    public:
        GestorVehiculos(int capacidadMaxima);
        ~GestorVehiculos();  // destructor libera lo que se guardó con new
        bool agregarVehiculo(Vehiculo* v);
        void mostrarTodos() const;
};

//Constructor de GestorVehiculos
GestorVehiculos::GestorVehiculos(int capacidadMaxima) {
    this->capacidadMaxima = capacidadMaxima;
    this->tope = 0;
}

//Agrega un nuevo Vehiculo sin importar de que tipo sea
bool GestorVehiculos::agregarVehiculo(Vehiculo* v) {
    if (tope >= capacidadMaxima) {
        return false;
    }
    vehiculos[tope] = v;
    tope++;
    return true;
}

//Recorre todos los vehiculos usando tope para saber cuando he guardado
void GestorVehiculos::mostrarTodos() const {
    for (int i = 0; i < tope; i++) {
        std::cout << "Precio: " << vehiculos[i]->getPrecio()
                   << " | Impuesto: " << vehiculos[i]->calcularImpuesto() << std::endl;
    }
}

//Libero los espacios que hice con new
GestorVehiculos::~GestorVehiculos() {
    for (int i = 0; i < tope; i++) {
        delete vehiculos[i];
    }
}

//La clase principal
int main() {
	//Defino cuanto tamaño va a tener mi garaje
    GestorVehiculos garaje(6);
    
    //Agrego diferentes tipos de Vehiculos, aquí queda evidenciado Objetos, Herencia y Polimorfismo
    garaje.agregarVehiculo(new Bus(85000.00, 6, 2018, 1200.0, "GBA-1234", "Mercedes-Benz"));
    garaje.agregarVehiculo(new Bus(92000.00, 6, 2021, 1350.0, "GBB-5678", "Hino"));
    garaje.agregarVehiculo(new Bus(78000.00, 6, 2016, 1100.0, "GBC-9012", "Internatl"));
    garaje.agregarVehiculo(new Camion(65000.00, 6, 2019, 4500.0, "GCM-3344", "Kenworth"));
    garaje.agregarVehiculo(new Moto(3800.00, 2, 2022, 8.0, "AMO-5566", "Yamaha"));
    garaje.agregarVehiculo(new Carro(21000.00, 4, 2020, 45.0, "PCA-7788", "Toyota"));

    std::cout << "==============================" << std::endl;
    std::cout << " Sistema Garaje Vehiculos" << std::endl;
    std::cout << "==============================" << std::endl;
    //Finalmente muestro todos los vehiculos sin importar de que tipo sean
    garaje.mostrarTodos();

    return 0;
}
