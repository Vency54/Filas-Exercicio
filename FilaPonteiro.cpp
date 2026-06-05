//Nome: João Victor Lima Venceslau

#include <iostream>
#include <string>
#include <iostream>
#include <conio.h>
#include <cstdlib>
#include <clocale>
#include <iomanip>
using namespace std;


struct No {
	float dado;
	No *prox;
};

struct Fila {
	No *ini;
	No *fim;
};

Fila* init() {
	Fila *f = new Fila;
	f->ini = NULL;
	f->fim = NULL;
	return f;
}

int isEmpty(Fila *f) {
	return (f->ini == NULL);
}

int count(Fila *f) {
	int k = 0;
	No *no;
	no = f->ini;
	while (no != NULL) {
		++k;
		no = no->prox;
	}
	return k;
}

void print(Fila *f) {
	No *no;
	no = f->ini;
	while (no != NULL) {
		cout << no->dado << endl;
		no = no->prox;
	}
}

void enqueue(Fila *f, float v) {
	No *no = new No;
	no->dado = v;
	no->prox = NULL;
	if (isEmpty(f)) {
		f->ini = no;
	}
	else
	{
		f->fim->prox = no;
	}
	f->fim = no;
}

float dequeue(Fila *f) {
	float ret;
	if (isEmpty(f)) {
		ret = -1;
	}
	else
	{
		No *no = f->ini;
		ret = no->dado;
		f->ini = no->prox;
		if (f->ini == NULL) {
			f->fim = NULL;
		}
		free(no);
	}
	return ret;
}

void freeFila(Fila *f) {
	No *no;
	no = f->ini;
	while (no != NULL) {
		No *temp = no->prox;
		free(no);
		no = temp;
	}
	delete(f);
}


int main()
{
	setlocale(LC_ALL, "Portuguese_Brazil.1252");
	Fila *senhasGeradas = new Fila;
	senhasGeradas = init();
	Fila *senhasAtendidas = new Fila;
	senhasAtendidas = init();

	int escolha;
	float senha;
	float atendida;

	while(true)
	{
		cout << "Senhas em espera: " << count(senhasGeradas) << endl << endl;
		if(isEmpty(senhasGeradas) == false)
		{
			cout << "Fila de Espera: " << endl;
			print(senhasGeradas);
			cout << endl;
		}

		if(isEmpty(senhasAtendidas) == false)
		{
			cout << "Senha atual: " << atendida << endl;
			cout << endl;
		}
		while(true)
		{
			string entrada_escolha;
			cout << "----- Menu do Banco de Dados -----" << endl
				 << "Digite: " << endl << "0. Sair" << endl
				 << "1. Gerar senha" << endl << "2. Realizar atendimento" << endl
				 << "Digite a opção: ";


			getline(cin, entrada_escolha);

			cout << endl;

			if(entrada_escolha.empty())
			{
				cout << "Digite uma opção!" << endl;
				cout << endl;
				continue;
			}

			bool valido = true;

			for(int i = 0; i < entrada_escolha.length(); i++)
			{
				if(!isdigit((unsigned char)entrada_escolha[i]))
				{
					valido = false;
					break;
				}
			}


			if(!valido)
			{
				cout << "Digite apenas números!" << endl;
				cout << endl;
				continue;
			}

			escolha = atoi(entrada_escolha.c_str());

			if(escolha < 0 || escolha > 2)
			{
				cout << "Opção inválida!" << endl;
				cout << endl;
				continue;
			}
			break;

		}


		if(escolha == 0)
		{
			if(isEmpty(senhasGeradas))
			{
				cout << "Encerrando o Programa..." << endl;
				cout << "Senhas atendidas: " << count(senhasAtendidas) << endl;
				freeFila(senhasAtendidas);
				freeFila(senhasGeradas);
				break;
			}
			cout << "Há senhas em espera" << endl << endl;;
			cout << "Pressione qualquer tecla...";
			_getch();
			system("cls");
		}

		else if(escolha == 1)
		{
			if(isEmpty(senhasGeradas))
			{
				senha = 1;
				enqueue(senhasGeradas, senha);
			}
			else 
			{
				senha++;
				enqueue(senhasGeradas, senha);
			}
			cout << endl;

		}



		else if(escolha == 2)
		{
			if(isEmpty(senhasGeradas))
			{
				cout << "Não há senhas na espera!" << endl << endl;
				cout << "Pressione qualquer tecla...";
				_getch();
				system("cls");
			}
			else
			{
				enqueue(senhasAtendidas, senhasGeradas->ini->dado);
				atendida = dequeue(senhasGeradas);
				cout << "Senha atendida: "
					 << atendida
					 << endl;
				cout << "Pressione qualquer tecla...";
				_getch();
			}
		}


		system("cls");
	}
	return 0;
}
