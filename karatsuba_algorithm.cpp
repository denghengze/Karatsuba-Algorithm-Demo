#include<stdio.h>
#include<math.h>
#include<stdlib.h>
#include<string.h>
#include<time.h>

typedef struct {
	int *data;
	int len;
} INT; 

INT init_number (const char *str) {
	INT a;
	a.len = strlen(str);
	a.data = (int*)malloc(a.len*sizeof(int));
	for(int i = 0; i< a.len ; i++){
		a.data[i] = str[a.len - 1 - i] - '0';
	}
	return a;
}

void free_number (INT a) {
	free(a.data);
	return ;
}

void print_number (INT a) {
	for(int i = a.len-1 ; i >= 0 ; i--) {
		printf("%d",a.data[i]);
	}
	return ;
}

INT add (INT a , INT b) {
	int max_len = a.len > b.len ? a.len : b.len ;
	INT c ;
	c.data = (int*)malloc((max_len +1)*sizeof(int));
	memset(c.data , 0 , (max_len +1)*sizeof(int) );
	int carry = 0;
	
	for (int i = 0 ; i <max_len || carry ; i++) {
		int sum = carry ;
		if(i < a.len) sum += a.data[i];
		if(i < b.len) sum += b.data[i];
		
		c.data[i] = sum%10 ;
		carry = sum /10 ;		
	}
	c.len = max_len + 1 ;
	
	while (c.len > 1 && c.data[c.len - 1]==0) {
		c.len -- ;
	}
	
	return c;
}

INT minus (INT a , INT b) {
	INT c ;
	c.data = (int *)malloc(a.len * sizeof(int));
	int borrow = 0 ;
	
	for (int i = 0 ; i < a.len ; i++ ) {
		int diff = a.data[i] - borrow;
		if( i < b.len ) {
			diff = diff - b.data[i];
		}
		if ( diff < 0 ) {
			diff += 10 ;
			borrow = 1 ;
		}else{
			borrow = 0 ;
		}
		c.data[i] = diff;
	}
	c.len = a.len ;
	
	while (c.len > 1 && c.data[c.len - 1] == 0) {
		c.len--;
	}
	
	return c ;
}

INT multiple (INT a , INT b ) {
	INT c ;
	c.len = a.len + b.len ;
	c.data = (int *)malloc(c.len * sizeof(int));//考虑使用:calloc(n_menber，size_of_element)
	memset(c.data , 0 , c.len * sizeof(int));
	
	for (int i = 0 ; i < a.len ; i++ ) {
		for (int j = 0 ; j < b.len ; j++ ) {
			c.data[i+j] += a.data[i] * b.data[j];
		}
	}
	
	int carry = 0 ;
	for (int i = 0 ; i < c.len ; i++ ) {
		int sum = c.data[i] + carry ;
		c.data[i] = sum % 10;
		carry = sum / 10 ;
	}
	
	while (c.len > 1 && c.data[c.len - 1] == 0) {
		c.len--;
	}
	
	return c ;
}

INT karatsuba (INT x , INT y ) {
	if( x.len <= 16 || y.len <= 16) {
		return multiple( x , y ) ;
	}
	int n = x.len > y.len ? x.len : y.len ;
	if ( n%2 != 0 ) n++ ;
	// void * realloc (void* pre_pointer , size_t total_bits)
	
	int m = n / 2 ;
	
	INT X, Y;
    X.len = x.len;
    X.data = (int *)malloc(x.len * sizeof(int));
    memcpy(X.data, x.data, x.len * sizeof(int));
    X.data = (int *)realloc(X.data, n * sizeof(int));
    for (int i = X.len; i < n; i++) X.data[i] = 0;
    X.len = n;

    Y.len = y.len;
    Y.data = (int *)malloc(y.len * sizeof(int));
    memcpy(Y.data, y.data, y.len * sizeof(int));
    Y.data = (int *)realloc(Y.data, n * sizeof(int));
    for (int i = Y.len; i < n; i++) Y.data[i] = 0;
    Y.len = n;
	
	INT x_high , x_low , y_high , y_low ;
	x_high.len = n - m ;
	x_low.len = m ;
	y_high.len = n - m ;
	y_low.len = m ;
	
	x_high.data = X.data + m ;
	x_low.data = X.data ;
	y_high.data = Y.data + m;
	y_low.data = Y.data ;
	
	INT r0 = karatsuba( x_high , y_high )  ;
	INT r1 = karatsuba( x_low , y_low ) ;
	INT sumx = add( x_high , x_low ) ;
	INT sumy = add( y_high , y_low ) ;
	INT r2 = karatsuba( sumx , sumy ) ;
	INT t1 = minus( r2 , r0 ) ;
	INT R2 = minus( t1 , r1 ) ;
	
	INT R0 ;
	R0.len = r0.len + 2 * m ;
	R0.data =  (int *)calloc(R0.len , sizeof(int));
	for (int i = 0 ; i < r0.len ; i++ ) {
		R0.data[i + 2 * m ] += r0.data[i] ;
	}
	while (R0.len > 1 && R0.data[R0.len - 1] == 0) {
		R0.len--;
	}
	
	INT R1 ;
	R1.len = R2.len + m ;
	R1.data =  (int *)calloc(R1.len , sizeof(int));
	for (int i = 0 ; i < R2.len ; i++ ) {
		R1.data[i + m ] += R2.data[i] ;
	}
	while (R1.len > 1 && R1.data[R1.len - 1] == 0) {
		R1.len--;
	}
	
	INT t2 = add( R0 , R1 ) ;
	INT result = add( t2 , r1) ;
	
	free_number(X);
	free_number(Y);
	free_number(r0);
	free_number(r1);
	free_number(sumx);
	free_number(sumy);
	free_number(t1);
	free_number(R2);
	free_number(r2);
	free_number(R0);
	free_number(R1);
	free_number(t2);
	
	return result ;
}

void generate_random_number(char *str, int len) {
    for (int i = 0; i < len; i++) {
        if (i == 0) {
            str[i] = (rand() % 9) + 1 + '0'; 
        } else {
            str[i] = (rand() % 10) + '0';
        }
    }
    str[len] = '\0';
}

int main() {
	srand(time(NULL));
	int test_length[100];
	for ( int i = 0 ; i < 100 ; i++ ) {
		test_length[i] = 100 + i*10 ;
	} 
	
    int num_tests = sizeof(test_length) / sizeof(test_length[0]);
    
    
    FILE *fp = fopen("data.csv", "w");
    if (fp == NULL) {
        printf("无法创建\n");
        return 1;
    }
	fprintf(fp, "Digits,Multiple_Time_ms,Karatsuba_Time_ms\n");
	
    for (int t = 0; t < num_tests; t++) {
        int len = test_length[t];

        char *str_x = (char *)malloc((len + 1) * sizeof(char));
        char *str_y = (char *)malloc((len + 1) * sizeof(char));

        generate_random_number(str_x, len);
       	generate_random_number(str_y, len);

        INT x = init_number(str_x);
        INT y = init_number(str_y);
        	
        double total_time1 = 0 ;
        double total_time2 = 0 ;

		printf("original multiple algorithm:");
			
		for ( int r = 0 ; r < 100 ; r++ ) {
			
			clock_t start_time1 = clock();

        	INT result1 = multiple(x, y);

        	clock_t end_time1 = clock();
        
        	double time_spent1 = (double)(end_time1 - start_time1) / CLOCKS_PER_SEC;
        	
        	total_time1 += time_spent1;
        	
			free_number(result1);
    	}
        
        printf(" digits: %4d d  spent: %.4f ms \n", len, total_time1 * 10);
        
        printf ("karatsuba`s algorithm ");
        
        for ( int r = 0 ; r < 100 ; r++ ) {
        	clock_t start_time2 = clock();

        	INT result2 = karatsuba(x, y);

        	clock_t end_time2 = clock();
        
        	double time_spent2 = (double)(end_time2 - start_time2) / CLOCKS_PER_SEC;
        
        	total_time2 += time_spent2;
        	
        	free_number(result2);
    	}
        printf(" digits: %4d d  spent: %.4f ms \n", len, total_time2 * 10);
        
        fprintf(fp, "%d,%.4f,%.4f\n", len, total_time1 * 10, total_time2 * 10);
        
        free_number(x);
        free_number(y);
        free(str_x);
        free(str_y);
    }
    
    fclose(fp);
    
    return 0;
}
//比较普通大数乘法与karatsuba算法的计算复杂度 
