/*
Uzupełnij kod. W sekcji oznaczonej USER CODE umieść definicję nowego typu danych (wskaźnika na funkcję) o nazwie fcnPtr, 
która pozwoli na definicję zmiennej ptr i przypisanie jej do funkcji harmonic_mean
*/
#include <stdio.h>
#include <stdlib.h> 

float harmonic_mean(float* x, int n){
    float sum = 0.0;
    for(int i=0; i<n; i++){
        sum += 1.0 / x[i];
    }

    return n/sum;
}

float array[] = {1.0, 2.0, 4.0};


int main(){
    //USER CODE BEGIN
    typedef float (*fcnPtr)(float*, int);
    //USER CODE END

    fcnPtr ptr = harmonic_mean;
    
    printf("Harmonic mean of an array: %.4f", ptr(array, 3));

    return 0;
}


