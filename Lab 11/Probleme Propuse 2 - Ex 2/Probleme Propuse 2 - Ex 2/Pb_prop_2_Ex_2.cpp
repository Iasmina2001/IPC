/* Fie o multime M de n caractere, date de utilizator de la tastatura.
Realizati un meniu interactiv cu urmatoarele optiuni:
0. Iesire.
1. Afisarea elementelor multimii in ordine descrescatoare.
2. Sa se afiseze cuvantul format din literele de pe pozitie impara.
3. Sa se calculeze suma reprezentarilor ASCII a elementelor multimii, apoi sa se
afiseze reprezentarea binara a sumei.
Exemplu:
daca multimea are elementele:
a, b, c
atunci suma este egala cu:
97 + 98 + 99 = 294
iar in binar este
0000000100100110.
Se vor utiliza operatii pe biti pentru aflarea valorilor bitilor.
Observatii:
- Se va utiliza alocarea dinamica de memorie;
- Pentru fiecare functionalitate se va crea o functie;
- Ultimul element al multimii este dat automat, fiind egal cu caracterul 'i';
- Elementele multimii sunt considerate citite corect, daca sunt strict litere mici;
- Pot fi citite maxim 50 de elemente. */

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define N_MIN_I32 (int)0
#define N_MAX_I32 (int)50

int n_i32, op_i32;
char * M_pac;

char * citesteMultime(int * n_pi32)
{
	char temp_c;
	char *M_pac = NULL;

	printf("n = ");
	scanf("%d", n_pi32);

	if (((*n_pi32) >= N_MIN_I32) && ((*n_pi32) <= N_MAX_I32))
	{
		M_pac = (char*)malloc((*n_pi32) * sizeof(char));
	}

	if (M_pac != NULL)
	{
		for (int i = 0; i < (*n_pi32); i++)
		{
			/* citeste valori de la tastatura pana apar valori plauzibile */
			do
			{
				scanf(" %c", &temp_c);
			} while (!((temp_c >= 'a') && (temp_c <= 'z')));

			M_pac[i] = temp_c;
		}
	}

	return M_pac;
}

void afisareMultimeInOrdineDescrescatoare(int n_i32, char * M_pac)
{
	char * MDescrescatoare_pac = NULL;
	int aux_i32;

	MDescrescatoare_pac = (char*)malloc(n_i32 * sizeof(char));

	if (MDescrescatoare_pac != NULL)
	{
		/* copierea elementelor din vectorul original */
		for (int i = 0; i < n_i32; i++)
		{
			MDescrescatoare_pac[i] = M_pac[i];
		}

		/* sortare descrescatoare a multimii MDescrescatoare_pac */
		for (int i = 0; i < (n_i32 - 1); i++)
		{
			for (int j = i + 1; j < n_i32; j++)
			{
				if (MDescrescatoare_pac[i] < MDescrescatoare_pac[j])
				{
					aux_i32 = MDescrescatoare_pac[i];
					MDescrescatoare_pac[i] = MDescrescatoare_pac[j];
					MDescrescatoare_pac[j] = aux_i32;
				}
			}
		}

		/* afisare multime sortata descrescator */
		for (int i = 0; i < n_i32; i++)
		{
			printf("%c ", MDescrescatoare_pac[i]);
		}
		printf("\n");

		/* stergere multime temporara pentru sortare descrescatoare */
		free(MDescrescatoare_pac);
	}
}

void afisareCuvantPozitiiImpare(int n_i32, char * M_pac)
{
	char cuvantPozImpare_ac[N_MAX_I32];
	int lungimeCuvantPozImpare_i32 = 0;

	for (int i = 0; i < n_i32; i++)
	{
		if (i & 1 == 1)    /* pozitia este impara */
		{
			cuvantPozImpare_ac[lungimeCuvantPozImpare_i32] = M_pac[i];
			lungimeCuvantPozImpare_i32++;
		}
	}

	if (lungimeCuvantPozImpare_i32 > 0)
	{
		cuvantPozImpare_ac[lungimeCuvantPozImpare_i32] = '\0';
		lungimeCuvantPozImpare_i32++;
		printf("%s\n", cuvantPozImpare_ac);
	}
}

void afisareReprezentareBinaraSumaCoduriAscii(int n_i32, char * M_pac)
{
	int sumaCoduriAscii_i32 = 0;
	int bitCurent_i32;

	for (int i = 0; i < n_i32; i++)
	{
		sumaCoduriAscii_i32 += M_pac[i];
	}

	for (int i = 31; i >= 0; i--)
	{
		bitCurent_i32 = (sumaCoduriAscii_i32 >> i) & 1;
		printf("%d", bitCurent_i32);
	}
	
	printf("\n");
}

int main()
{
	M_pac = citesteMultime(&n_i32);

	do
	{
		printf("\n0. Iesire.\n");
		printf("1. Afisarea elementelor multimii in ordine descrescatoare.\n");
		printf("2. Sa se afiseze cuvantul format din literele de pe pozitie impara.\n");
		printf("3. Sa se calculeze suma reprezentarilor ASCII a elementelor multimii, apoi sa se\n" \
			"afiseze reprezentarea binara a sumei.\n");

		printf("Introduceti optiunea: ");
		scanf("%d", &op_i32);

		switch (op_i32)
		{
		case 0:
			free(M_pac);
			break;
		case 1:
			afisareMultimeInOrdineDescrescatoare(n_i32, M_pac);
			break;
		case 2:
			afisareCuvantPozitiiImpare(n_i32, M_pac);
			break;
		case 3:
			afisareReprezentareBinaraSumaCoduriAscii(n_i32, M_pac);
			break;
		}
	} while (op_i32 != 0);
	return 0;
}