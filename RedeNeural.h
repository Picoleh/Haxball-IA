#pragma once

#include<vector>
#include<time.h>
#include <cstdlib>
#include<iostream>
#include "Physics.h"
using namespace std;

struct Neuronio{
	vector<double> pesos;
	double bias;
	double valorSaida;
};

struct Camada{
	vector<Neuronio> neuronios;
};

class RedeNeural{
private:
	int qtdPesos;
	vector<double> camadaInput;
	vector<Camada> camadas;
public:
	int id;
	double pontuacao;
	double sigmoid(double x);
	double relu(double x);
	RedeNeural(int qtdCamadasEscondidas, int qtdNeuroniosInput, int qtdNeuroniosEscondida, int qtdNeuroniosOutput, int id);
	void calcSaidas();
	vector<double> getSaidas();
	int getQtdPesos();
	int getQtdPesos(int indexCamada);
	vector<Camada> getCamadas();
	void updateInputs(vector<double> inputs);
	void updatePeso(int c, int n, int p, double value);
	void copyPesos(RedeNeural& rede);
	void printPesos();
	void randomPesos();
	float getPeso(int x);
};

