#include <stdio.h>
int issubsequence(int* p,int len,
int MINRUN);
int main(){
int arr[15] ={2, 4, 4, 3, -1, -2, -2, 5, 6, 5, 4, 3, 2, 3, 4};
int minrun = 4;
	int len = sizeof(arr)/sizeof(arr[0]);
printf("%d",issubsequence(arr,len,minrun));	
}
int issubsequence(int* p,int len,int MINRUN){
	int i = 0;
	int run_count = 0,bad_count = 0;
	int run = 0;
	int ret= 0;
		while(i < len){
		int decreasing = 0;
		if(i+1 < len && p[i] > p[i+1]){
			decreasing = 1;
		}else decreasing = 0;
		int j  = i;
		while(j < len){
			if(decreasing){
				if(p[j] > p[j+1]){
					j++;
				}else break;
			}
			if(!decreasing) {
				if(p[j] < p[j+1]){
					j++;
				}else break;
			}
			int lenth = j - i + 1;
			if(lenth < MINRUN){
				int need = MINRUN - lenth;
				int avaliable = len - j + 1;
				int take = (need < avaliable) ? need : avaliable;
				bad_count = take;
				j += take;
				lenth += take;
				run_count ++;
				i = j + 1;
			}
			}
		}
		return bad_count; 
}


	/*while(run < MINRUN){
			ret = i+1;
			run ++;
			
		}*/
