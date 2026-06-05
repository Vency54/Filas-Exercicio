//Nome: João Victor Lima Venceslau

#include <iostream>
#include <string>
#include <iostream>
#include <conio.h>
#include <cstdlib>
#include <clocale>
#include <iomanip>
using namespace std;

#define MAX 10

struct Fila
{
	int ini;
	int fim;
	float nos[MAX];
};

Fila* init()
{
	Fila *f = new Fila;
	f->ini = 0;
	f->fim = 0;
	return f;
}

int isEmpty(Fila *f)
{
	return (f->ini == f->fim);
}

int incrementa(int i)
{
	return (i == MAX ? 0 : ++i);
}

int count(Fila *f)
{
	int k = 0;
	int i = f->ini;
	while (i != f->fim)
	{
		k++;
		i = incrementa(i);
	}
	return k;
}

void print(Fila *f)
{
	int i = f->ini;
	while (i != f->fim)
	{
		cout << f->nos[i] << endl;
		i = incrementa(i);
	}
	cout << "------------" << endl;
}

int enqueue(Fila *f, float v)
{
	int podeEnfileirar = (incrementa(f->fim) != f->ini);
	if (podeEnfileirar)
	{
		f->nos[f->fim] = v;
		f->fim = incrementa(f->fim);
	}
	return podeEnfileirar;
}

float dequeue(Fila *f)
{
	float ret;
	if (isEmpty(f))
	{
		ret = -1;
	}
	else
	{
		ret = f->nos[f->ini];
		f->ini = incrementa(f->ini);
	}
	return ret;
}

void freeFila(Fila *f)
{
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
			else if(count(senhasGeradas) <= MAX - 1)
			{
				senha++;
				enqueue(senhasGeradas, senha);
			}
			else
			{
				cout << "Limite de senhas atingido!" << endl << endl;
				cout << "Pressione qualquer tecla...";
				_getch();
				system("cls");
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
				enqueue(senhasAtendidas, senhasGeradas->nos[senhasGeradas->ini]);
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
