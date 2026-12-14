/* Fie un sir format din n nume de tari, date de utilizator de la tastatura.
Realizati un meniu interactiv cu urmatoarele optiuni:
0. Iesire
1. Afisarea tarilor in ordine invers alfabetica.
2. Sa se copieze intr-un vector primul caracter din numele tarilor, apoi sa se afiseze
pe ecran.
3. Sa se afiseze reprezentarea binara a lungimii fiecarei tari. Se vor utiliza operatii
pe biti pentru aflarea valorilor bitilor.
Observatii:
- Se va utiliza alocarea dinamica de memorie;
- Pentru fiecare functionalitate se va crea o functie;
- Numele tarii este considerat citit corect daca, are cel putin 3 caractere, prima
litera este litera mare si restul sunt litere mici;
- Prima tara este data automat, fiind egala cu "Franta".
- Problema se va rezolva folosind siruri de siruri de caractere. */

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LUNGIME_MAXIMA_CUVANT_TARA_I32 (int)100
#define LUNGIME_MAXIMA_SIR_TARI_I32 (int)1000

int n_i32, m_i32, op_i32;
char * tari_pac;

bool validareNumeTara(char * numeTara_pac)
{
	bool valid_b = true;
	int n_i32 = strlen(numeTara_pac);

	if ((n_i32 < 3) || (numeTara_pac[0] < 'A') || (numeTara_pac[0] > 'Z'))
	{
		valid_b = 0;
	}

	for (int i = 1; i < n_i32; i++)
	{
		if ((numeTara_pac[i] < 'a') || (numeTara_pac[i] > 'z'))
		{
			valid_b = 0;
		}
	}

	return valid_b;
}

void obtineNumarulDeTariSiLungimeaMaximaAUneiTari(int * n_pi32, int * m_pi32, char * sirDeTari_pac)
{
	int i_i32 = 0, j_i32 = 0;
	int nrDeTari_i32 = 0;
	int lungimeMaximaTara_i32 = 0;
	int lungimeTara_i32 = 0;
	bool numeTaraValid_b = false;
	bool esteSeparator_b;
	char tara_ac[LUNGIME_MAXIMA_CUVANT_TARA_I32];

	/* elimina ultimul caracter de linie noua din sir */
	if (sirDeTari_pac[strlen(sirDeTari_pac) - 1] == '\n')
	{
		sirDeTari_pac[strlen(sirDeTari_pac) - 1] = '\0';
	}

	do
	{
		/* sare peste separatori */
		do
		{
			esteSeparator_b = (strchr(" ,.!_()", sirDeTari_pac[i_i32]) != NULL);
			if (true == esteSeparator_b)
			{
				i_i32++;
			}
		} while ((true == esteSeparator_b) && (i_i32 < strlen(sirDeTari_pac)));

		/* formeaza un cuvant */
		memset(tara_ac, 0, sizeof(tara_ac));
		j_i32 = 0;
		do
		{
			esteSeparator_b = (strchr(" ,.!_()", sirDeTari_pac[i_i32]) != NULL);

			if (false == esteSeparator_b)
			{
				tara_ac[j_i32] = sirDeTari_pac[i_i32];
				j_i32++;
				i_i32++;
			}
		} while ((false == esteSeparator_b) && (i_i32 < strlen(sirDeTari_pac)));

		/* adauga caracterul de final pentru tara curenta */
		tara_ac[j_i32] = '\0';
		j_i32++;

		if (true == validareNumeTara(tara_ac))
		{
			printf("%s\n", tara_ac);
			lungimeTara_i32 = strlen(tara_ac);
			nrDeTari_i32++;
			if (lungimeTara_i32 > lungimeMaximaTara_i32)
			{
				/* adauga un caracter in plus pentru terminator de sir */
				lungimeMaximaTara_i32 = lungimeTara_i32 + 1;
			}
		}
	} while (i_i32 < strlen(sirDeTari_pac));

	printf("\n");

	(*n_pi32) = nrDeTari_i32;
	(*m_pi32) = lungimeMaximaTara_i32;
}

void populeazaMatriceaDeTari(char * matriceTari_pac, char * sirDeTari_pac)
{
	int i_i32 = 0, j_i32 = 0;
	int nrDeTari_i32 = 0;
	int lungimeTara_i32 = 0;
	char tara_ac[LUNGIME_MAXIMA_CUVANT_TARA_I32];
	bool esteSeparator_b;

	do
	{
		/* sare peste separatori */
		do
		{
			esteSeparator_b = (strchr(" ,.!_()", sirDeTari_pac[i_i32]) != NULL);
			if (true == esteSeparator_b)
			{
				i_i32++;
			}
		} while ((true == esteSeparator_b) && (i_i32 < strlen(sirDeTari_pac)));

		/* formeaza un cuvant */
		memset(tara_ac, 0, sizeof(tara_ac));
		j_i32 = 0;
		do
		{
			esteSeparator_b = (strchr(" ,.!_()", sirDeTari_pac[i_i32]) != NULL);

			if (false == esteSeparator_b)
			{
				tara_ac[j_i32] = sirDeTari_pac[i_i32];
				j_i32++;
				i_i32++;
			}
		} while ((false == esteSeparator_b) && (i_i32 < strlen(sirDeTari_pac)));

		/* adauga caracterul de final pentru tara curenta */
		tara_ac[j_i32] = '\0';
		j_i32++;

		if (true == validareNumeTara(tara_ac))
		{
			lungimeTara_i32 = strlen(tara_ac);
			strcpy(matriceTari_pac + nrDeTari_i32 * m_i32, tara_ac);
			nrDeTari_i32++;
		}
	} while (i_i32 < strlen(sirDeTari_pac));
}

char * citesteTari(int * n_pi32, int * m_pi32)
{
	char sirDeTari_ac[LUNGIME_MAXIMA_SIR_TARI_I32], *matriceTari_pac = NULL;

	/* citeste sirul de tari separat prin spatii si semne de punctuatie */
	fgets(sirDeTari_ac, LUNGIME_MAXIMA_SIR_TARI_I32, stdin);

	obtineNumarulDeTariSiLungimeaMaximaAUneiTari(n_pi32, m_pi32, sirDeTari_ac);

	matriceTari_pac = (char *)malloc((*n_pi32) * (*m_pi32) * sizeof(char));

	if (NULL != matriceTari_pac)
	{
		populeazaMatriceaDeTari(matriceTari_pac, sirDeTari_ac);
	}

	return matriceTari_pac;
}

void afisareTari(int n_i32, int m_i32, char * tari_pac)
{
	for (int i_i32 = 0; i_i32 < n_i32; i_i32++)
	{
		printf("%s\n", tari_pac + i_i32 * m_i32);
	}
	printf("\n");
}

void afisareDescrescatoare(char * tari_pac, int n_i32, int m_i32)
{
	char *copie_pac = (char *)malloc(n_i32 * m_i32 * sizeof(char));
	char aux_ac[LUNGIME_MAXIMA_CUVANT_TARA_I32];

	if (copie_pac != NULL)
	{
		for (int i = 0; i < n_i32; i++)
		{
			strcpy(copie_pac + i * m_i32, tari_pac + i * m_i32);
		}

		for (int i = 0; i < n_i32 - 1; i++)
		{
			for (int j = i + 1; j < n_i32; j++)
			{
				if (strcmp(copie_pac + i * m_i32, copie_pac + j * m_i32) < 0)
				{
					strcpy(aux_ac, copie_pac + i * m_i32);
					strcpy(copie_pac + i * m_i32, copie_pac + j * m_i32);
					strcpy(copie_pac + j * m_i32, aux_ac);
				}
			}
		}

		for (int i = 0; i < n_i32; i++)
		{
			printf("%s\n", copie_pac + i * m_i32);
		}
	}
	else
	{
		printf("Eroare la alocare!\n");
	}

	free(copie_pac);
}

void afisareInitiale(char * tari_pac, int n_i32, int m_i32)
{
	char * initiale_pac = (char *)malloc((n_i32 + 1) * sizeof(char));

	if (initiale_pac != NULL)
	{
		for (int i_i32 = 0; i_i32 < n_i32; i_i32++)
		{
			initiale_pac[i_i32] = tari_pac[i_i32 * m_i32];
		}

		initiale_pac[n_i32] = '\0';

		printf("Initialele tarilor: %s\n", initiale_pac);
	}

	free(initiale_pac);
}

void afisareLungimiBinare(char * tari_pac, int n_i32, int m_i32)
{
	int lungime_i32;
	int bit_i32;

	for (int i_i32 = 0; i_i32 < n_i32; i_i32++)
	{
		lungime_i32 = strlen(tari_pac + i_i32 * m_i32);

		printf("%s (%d): ", tari_pac + i_i32 * m_i32, lungime_i32);

		for (int j_i32 = 7; j_i32 >= 0; j_i32--)
		{
			bit_i32 = (lungime_i32 >> j_i32) & 1;
			printf("%d", bit_i32);
		}

		printf("\n");
	}
}

int main()
{
	tari_pac = citesteTari(&n_i32, &m_i32);
	afisareTari(n_i32, m_i32, tari_pac);

	do
	{
		printf("\nMENIU\n");
		printf("0. Iesire\n");
		printf("1. Afisare invers alfabetica\n");
		printf("2. Afisare initiale\n");
		printf("3. Lungimi in binar\n");
		printf("Optiune: ");
		scanf("%d", &op_i32);

		switch (op_i32)
		{
		case 0:
			free(tari_pac);
			break;
		case 1:
			afisareDescrescatoare(tari_pac, n_i32, m_i32);
			break;
		case 2:
			afisareInitiale(tari_pac, n_i32, m_i32);
			break;
		case 3:
			afisareLungimiBinare(tari_pac, n_i32, m_i32);
			break;
		}

	} while (op_i32 != 0);
	return 0;
}