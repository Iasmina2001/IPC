/* Fie o multime M de n numere intregi, date de utilizator de la tastatura.
Realizati un meniu interactiv cu urmatoarele optiuni:
0. Iesire.
1. Afisarea elementelor multimii in ordine crescatoare.
2. Sa se afiseze elementele care apar de mai multe ori in vector.
3. Sa se afiseze toate elementele multimii care sunt mai mici cu 1 decat o putere
a lui 2. Se vor folosii operatii pe biti pentru aflarea elementelor mai mici cu 1
decat o putere a lui 2.
Observatii:
- Se va utiliza alocarea dinamica de memorie;
- Pentru fiecare functionalitate se va crea o functie;
- Ultimul element al multimii este dat automat, fiind egal cu numarul de elemente
ale multimii;
- Elementele multimii sunt considerate citite corect, daca sunt cuprinse in
intervalul[1; 100];
- Pot fi citite maxim 100 de elemente. */

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define MIN_MULTIME_M_I32 (int)1u
#define MAX_MULTIME_M_I32 (int)100u
#define NR_MAXIM_ELEMENTE_I32 (int)100u

int n_i32, op_i32;
int * M_pai32;

int * citesteMultime(int * n_pi32)
{
	int temp_i32, *M_pai32 = NULL;

	printf("n = ");
	scanf("%d", n_pi32);

	M_pai32 = (int*)malloc((*n_pi32) * sizeof(int));

	if (M_pai32 != NULL)
	{
		for (int i = 0; i < (*n_pi32); i++)
		{
			/* citeste valori de la tastatura pana apar valori plauzibile */
			do
			{
				scanf("%d", &temp_i32);
			} while (!((temp_i32 >= MIN_MULTIME_M_I32) && (temp_i32 <= MAX_MULTIME_M_I32)));

			M_pai32[i] = temp_i32;
		}
	}

	return M_pai32;
}

void afisareMultimeInOrdineCrescatoare(int n_i32, int * M_pai32)
{
	int * MCrescatoare_pai32 = NULL;
	int aux_i32;

	MCrescatoare_pai32 = (int*)malloc(n_i32 * sizeof(int));

	if (MCrescatoare_pai32 != NULL)
	{
		/* copierea elementelor din vectorul original */
		for (int i = 0; i < n_i32; i++)
		{
			MCrescatoare_pai32[i] = M_pai32[i];
		}

		/* sortare crescatoare a multimii MCrescatoare_pai32 */
		for (int i = 0; i < n_i32 - 1u; i++)
		{
			for (int j = i + 1; j < n_i32; j++)
			{
				if (MCrescatoare_pai32[i] > MCrescatoare_pai32[j])
				{
					aux_i32 = MCrescatoare_pai32[i];
					MCrescatoare_pai32[i] = MCrescatoare_pai32[j];
					MCrescatoare_pai32[j] = aux_i32;
				}
			}
		}

		/* afisare multime sortata crescator */
		for (int i = 0; i < n_i32; i++)
		{
			printf("%d ", MCrescatoare_pai32[i]);
		}
		printf("\n");

		/* stergere multime temporara pentru sortare crescatoare */
		free(MCrescatoare_pai32);
	}
}

void afisareElementeNesingulare(int n_i32, int * M_pai32)
{
	int nrAparitiiElementCurent_i32;
	bool existaElementeNesingulare_b = false;
	bool elementulAparePePozitieAnterioara_b;

	for (int i = 0; i < n_i32; i++)
	{
		nrAparitiiElementCurent_i32 = 0;
		elementulAparePePozitieAnterioara_b = false;

		for (int j = 0; j < i; j++)
		{
			if (M_pai32[i] == M_pai32[j])
			{
				elementulAparePePozitieAnterioara_b = true;
			}
		}

		if (false == elementulAparePePozitieAnterioara_b)
		{
			for (int j = 0; j < n_i32; j++)
			{
				if (M_pai32[i] == M_pai32[j])
				{
					nrAparitiiElementCurent_i32++;
				}
			}

			if (nrAparitiiElementCurent_i32 > 1)
			{
				/* Elementul curent se afla de mai multe ori in vector */
				printf("%d ", M_pai32[i]);

				existaElementeNesingulare_b = true;
			}
		}
	}

	if (true == existaElementeNesingulare_b)
	{
		printf("\n");
	}
}

/*
x = 2^k - 1

De exemplu:
3 = 2^2 - 1
00000011
7 = 2^3 - 1
00000111
15 = 2^4 - 1
00001111
31 = 2^5 - 1
00011111
63 = 2^6 - 1
00111111

De exemplu, pentru x = 7:

  0111  (7)
& 1000  (8)
------
  0000

=> Conditia de verificare
(x & (x + 1)) == 0
*/
void afisareElementeMaiMiciCuUnuDecatOPutereALuiDoi(int n_i32, int * M_pai32)
{
	bool existaElementeMaiMiciCuUnuDecatOPutereALuiDoi_b = false;
	bool elementulAparePePozitieAnterioara_b;

	for (int i = 0; i < n_i32; i++)
	{
		elementulAparePePozitieAnterioara_b = false;

		for (int j = 0; j < i; j++)
		{
			if (M_pai32[i] == M_pai32[j])
			{
				elementulAparePePozitieAnterioara_b = true;
			}
		}

		if ((false == elementulAparePePozitieAnterioara_b) && ((M_pai32[i] & (M_pai32[i] + 1)) == 0))
		{
			printf("%d ", M_pai32[i]);

			existaElementeMaiMiciCuUnuDecatOPutereALuiDoi_b = true;
		}
	}
	
	if (true == existaElementeMaiMiciCuUnuDecatOPutereALuiDoi_b)
	{
		printf("\n");
	}
}

int main()
{
	M_pai32 = citesteMultime(&n_i32);

	do
	{
		printf("\n0. Iesire.\n");
		printf("1. Afisarea elementelor multimii in ordine crescatoare.\n");
		printf("2. Sa se afiseze elementele care apar de mai multe ori in vector.\n");
		printf("3. Sa se afiseze toate elementele multimii care sunt mai mici cu 1 decat o putere\n" \
			"a lui 2. Se vor folosii operatii pe biti pentru aflarea elementelor mai mici cu 1\n" \
			"decat o putere a lui 2.\n");

		printf("Introduceti optiunea: ");
		scanf("%d", &op_i32);

		switch (op_i32)
		{
		case 0:
			if (M_pai32 != NULL)
			{
				free(M_pai32);
			}
			break;
		case 1:
			afisareMultimeInOrdineCrescatoare(n_i32, M_pai32);
			break;
		case 2:
			afisareElementeNesingulare(n_i32, M_pai32);
			break;
		case 3:
			afisareElementeMaiMiciCuUnuDecatOPutereALuiDoi(n_i32, M_pai32);
			break;
		default:
		    break;
		}
	} while (op_i32 != 0);
	return 0;
}