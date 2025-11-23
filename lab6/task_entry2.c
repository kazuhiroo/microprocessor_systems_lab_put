/*
Uzupełnij kod. W sekcji oznaczonej USER CODE umieść definicję/deklarację wskaźnika na strukturę Data o nazwie ptr. Przypisz
polu buffer wartość zmiennej globalnej buffer, a polu N jej rozmiar (liczbę elementów)
*/
#include <stdio.h>
#include <stdlib.h> 


typedef struct {
    int* buffer;
    int N;
} Data;

int buffer[] = {10, 15, 16, 21, 30};

int main(void){
    //USER CODE BEGIN

    Data temp = {buffer, 5};
    Data* ptr = &temp; 
    //USER CODE END
    for(int i = 0; i<ptr->N; i++){
        printf("%d, ", ptr->buffer[i]);
    }


    return 0;
}