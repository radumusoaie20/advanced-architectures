#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CLI_SIZE 32

/*
   Merge sort lucreaza pe principiul Divide-et-Impera. Rezolva problema
   sortarii unui vector de n elemente in subprobleme de sortare a 2 vectori de n/2 elemente,
   iar recursiv se realizeaza acest lucru pana se ajunge la un singur element, dupa
   care are loc o faza de merge (de unde vine si numele), in care 2 "subvectori" adiacenti
   sunt combinati cat sa fie sortati, acest lucru repetandu-se pana se ajunge la sortarea
   primilor 2 vectori realizati de n/2 elemente.
*/

// Uneste 2 subvectori ai vectorului arr
// primul subvector este arr[left...mid]
// al doilea este arr[mid+1...right]
void merge(int arr[], int left, int mid, int right) {

    int sizeLeft = mid - left + 1; // marime subvector stang
    int sizeRight = right - mid;
   
    // vectori temporari 
    int leftArr[sizeLeft];
    int rightArr[sizeRight];
   
   // copiere date
   for(int i = 0; i < sizeLeft; i++)
   	leftArr[i] = arr[left + i];
   
   for(int j = 0; j < sizeRight; j++)
   	rightArr[j] = arr[mid + 1 + j];
   	
   // realizam acum o interclasare intre cei doi vectori
   // vom avea astfel arr[left...right] completat cu valorile in ordine crescatoare
   
   int i = 0, j = 0;
   int k = left; // incepem din stanga
   
   while(i < sizeLeft && j < sizeRight){
   
   	if(leftArr[i] <= rightArr[j]){
   		arr[k] = leftArr[i];
   		i++;
   	}
   	
   	else{
   	    	arr[k] = rightArr[j];
   	    	j++;
   	}
   	
   	k++;
   }
   
   // se copiaza ce a ramas din leftArr
   while(i < sizeLeft){
   
   	arr[k] = leftArr[i];
   	i++;
   	k++;
   
   }
   
   // se copiaza ce a ramas din rightArr
   while(j < sizeRight){
   	
  	arr[k] = rightArr[j];
  	j++;
  	k++;
  
  }  
   
}

// rezolvarea prin divide-et-impera (prin recursivitate)
// pentru arr[left...right], vom sorta arr[left...mid] si arr[mid+1...right] si tot asa

void mergeSort(int arr[], int left, int right){
	
	if(left >= right)
		return; // nu are sens, trebuie ca stanga sa fie mai mica decat dreapta
		
	int mid = (left + right) / 2;
	
	// subprobleme
	mergeSort(arr, left, mid);
	mergeSort(arr, mid + 1, right);
	
	// pasul de intoarcere si imbinare a solutiilor
	merge(arr, left, mid, right);

}


// printeaza un vector arr, care e de lungime n
// delimitator e folosit pentru sirul dintre valori
// endChar e folosit la finalul functiei
void printArray(int arr[], int n, char delimitator, char endChar){

	for(int i = 0; i < n; i++){
		printf("%i%c", arr[i], delimitator);
	}
	
	printf("%c", endChar);

}

void showHelp() {

	printf("Program pentru sortarea unui vector (foloseste Merge sort in spate)\n");
	printf("Pentru a utiliza programul acesta se ruleaza astfel spre exemplu: \n\n");
	printf("sort -v 3 1 5 2 9 \n\n");
	printf("Care va rezulta in afisajul la: \n");
	printf("Vectorul sortat crescator este: 1 2 3 5 9\n\n");
	
		
	printf("Exista urmatoarele flag-uri: \n\n");
	printf("\t-v => simbolizeaza inceputul elementelor de tip intregi ale vectorului(urmat de maxim 32 de numere)\n");
	printf("\t--help => afiseaza pagina de help din cadrul programului\n\n");
}


int main(int argc, char* args[]) {

	char* argument;
	for(int i = 1; i < argc; i++) {
	
		argument = *(args + i);
		
		if((strcmp(argument, "--help") == 0)) {
		      if(i == 1){
			
			showHelp();
			return 0;
		      
		      }
		      else{
		        printf("Comanda invalida, te refereai la sort --help?\n\n");
		        return 1;
		      }
		}
		
		if((strcmp(argument, "-v") == 0)){
			
			int vector[MAX_CLI_SIZE];
			
			int number;
			char* endptr;
			
			for(int j = i + 1; j < argc; j++){
				
				argument = *(args + j);
				
				number = strtol(argument, &endptr, 10);
				
				if(*endptr != '\0'){
					printf("Eroare de conversie...\n");
					return 1;
				}
				
				
			      	vector[j - i - 1] = number;
			
			}
			
			int n = (argc - i - 1);
			
			mergeSort(vector, 0, n - 1);
			
			printf("Vectorul sortat crescator este: "); 
			printArray(vector, n, ' ', '\n');
			
			return 0;
		
		}
		
		else {
			printf("Comanda invalida...\n");
		}	
	}
		
	return 0;

}
