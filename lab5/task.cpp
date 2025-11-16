/*
Uzupełnij kod. W sekcji oznaczonej jako USER CODE umieść:
1. Definicję złożonego typu danych, zawierającego trzy pola:
- N - liczbę całkowitą,
- array - wskaźnik na liczbę całkowitą,
- op - wskaźnik na funkcję (przyjmującą liczbę całkowitą i zwracającą liczbę zmiennoprzecinkową (float)).
2. Definicję zmiennej globalnej zdefiniowanego typu złożonego. Do inicjalizacji pól zmiennej wykorzystaj zmienną globalną array i funkcję
function.
3. Definicję wskaźnikowej zmiennej globalnej o nazwie mdl. Przypisz tej zmiennej adres zdefiniowanej w poprzednim pkt. struktury.
*/

#include <stdio.h>

float function(int x){ return (float)(2*x); }
int array[] = {1, 3, 5, 7};


/* USER CODE Begin */

// 1 
typedef struct{
   int N;
   int* array;
   float (*op)(int);

} MainStruct;

// 2
MainStruct NewStruct = {4, array, function};
// 3
MainStruct *mdl = &NewStruct;
/* USER CODE End */

int main()
{
   for(int i = 0; i < mdl->N; i++)
   printf("%.2f ", mdl->op( mdl->array[i] ) );

   return 0;
}
