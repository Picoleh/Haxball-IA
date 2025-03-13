#include "RedeNeural.h"

double RedeNeural::relu(double x){
    if(x < 0){
        return 0;
    }
    else{
        if(x < 10000){
            return x;
        }
        else{
            return 10000;
        }
    }
}

double RedeNeural::sigmoid(double x){
    if(1.f / (1.f + exp(-x)) > 0.5f)
        return 1.f;
    else
        return 0.f;
}

RedeNeural::RedeNeural(int qtdCamadasEscondidas, int qtdNeuroniosInput, int qtdNeuroniosEscondida, int qtdNeuroniosOutput, int id){
    // Variaveis
    this->qtdPesos = 0;
    this->id = id;
    pontuacao = 0.f;
    camadaInput = vector<double>(qtdNeuroniosInput);
    // *

    // Criação camadas escondidas
	for(int i = 0; i < qtdCamadasEscondidas; i++){
		Camada camada;
        for(int j = 0; j < qtdNeuroniosEscondida; j++){
            Neuronio n;
            int qtdPesos = i == 0 ? qtdNeuroniosInput : qtdNeuroniosEscondida;
            for(int k = 0; k < qtdPesos; k++){
                n.pesos.push_back(Physics::getRandomNumberBetweenDefault());
                this->qtdPesos++;
            }

            n.bias = Physics::getRandomNumberBetweenDefault();
            camada.neuronios.push_back(n);
        }

        camadas.push_back(camada);
	}

    // Criação camada de output
    Camada camadaOut;
    for(int i = 0; i < qtdNeuroniosOutput; i++){
        Neuronio n;
        int qtdPesos = qtdNeuroniosEscondida;
        for(int k = 0; k < qtdPesos; k++){
            n.pesos.push_back(Physics::getRandomNumberBetweenDefault());
            this->qtdPesos++;
        }

        n.bias = Physics::getRandomNumberBetweenDefault();
        camadaOut.neuronios.push_back(n);
    }
    camadas.push_back(camadaOut);
}

void RedeNeural::calcSaidas(){
    // Saidas da camada de input para a primeira escondida
    for(int i = 0; i < camadas[0].neuronios.size(); i++){
        double somatorio = 0;
        for(int j = 0; j < camadaInput.size(); j++){
            somatorio += camadaInput[j] * camadas[0].neuronios[i].pesos[j];
        }

        camadas[0].neuronios[i].valorSaida = sigmoid(somatorio);
    }

    // Saidas da camadas escondidas para as demais escondidas e de saida
    for(int k = 1; k < camadas.size(); k++){
        for(int i = 0; i < camadas[k].neuronios.size(); i++){
            double somatorio = 0;
            for(int j = 0; j < camadas[k-1].neuronios.size(); j++){
                somatorio += camadas[k-1].neuronios[j].valorSaida * camadas[k].neuronios[i].pesos[j];
            }

            if(k == camadas.size() - 1)
                camadas[k].neuronios[i].valorSaida = sigmoid(somatorio);
            else
                camadas[k].neuronios[i].valorSaida = sigmoid(somatorio);


        }
    }
}

vector<double> RedeNeural::getSaidas(){
    vector<double> saidas;
    for(int i = 0; i < this->camadas[camadas.size() - 1].neuronios.size(); i++){
        saidas.push_back(this->camadas[camadas.size() - 1].neuronios[i].valorSaida);
    }
    return saidas;
}

int RedeNeural::getQtdPesos(){
    return this->qtdPesos;
}

int RedeNeural::getQtdPesos(int indexCamada){
    if(indexCamada == 0)
        return camadaInput.size();
    else
        return camadas[indexCamada - 1].neuronios.size();
}

vector<Camada> RedeNeural::getCamadas(){
    return this->camadas;
}

void RedeNeural::updateInputs(vector<double> inputs){
    if(camadaInput.size() != inputs.size())
        return;

    for(int i = 0; i < inputs.size(); i++){
        camadaInput[i] = inputs[i];
    }
}

void RedeNeural::updatePeso(int c, int n, int p, double value){
    camadas[c].neuronios[n].pesos[p] = value;
}

void RedeNeural::copyPesos(RedeNeural& rede){
    for(int i = 0; i < camadas.size(); i++){
        for(int j = 0; j < camadas[i].neuronios.size(); j++){
            camadas[i].neuronios[j].pesos = rede.camadas[i].neuronios[j].pesos;
            camadas[i].neuronios[j].bias = rede.camadas[i].neuronios[j].bias;
        }
    }
}

void RedeNeural::printPesos(){
    int i = 0;
    for(Camada c : camadas){
        for(Neuronio n : c.neuronios){
            for(double peso : n.pesos){
                cout << "Peso " << i++ << ": " << peso << "\n";
            }
        }
    }
    cout << "\n";
}

void RedeNeural::randomPesos(){
    for(Camada c : camadas){
        for(Neuronio n : c.neuronios){
            for(double peso : n.pesos){
                peso = Physics::getRandomNumberBetweenDefault();
            }
        }
    }
}

float RedeNeural::getPeso(int x){
    int i = 0;
    for(Camada c : camadas){
        for(Neuronio n : c.neuronios){
            for(double peso : n.pesos){
                if(i++ == x)
                    return peso;
            }
        }
    }
}


