#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define F 15
#define C 15
#define X 10 //numero de palabras que comparas con las de la sopa

typedef struct{
	
	char pal[30];
	char login_c;
	int correctas;
	char login[20];
	char pass[20];
	char usuario[20];
	
	
}palabras;

void ImprimeSopa();
int Menu();
int Numero_aleatorio();
void Busca_letras(char **sopa);
void Seleccionar_matriz(char **sopa, int op);
void Cargar_matriz(char **sopa, FILE *Arc);
void copia_matriz(char **sopa, char **copia);
void restaura_matriz(char **sopa, char **copia);
int verificar_palabra(char palabra[], int tam, palabras *save, int conta2);
void Seleccion_palabras(palabras *save, int op);
void Registrarse();
void Guardar_historial(palabras *save, int conta);
void Historial();
int Iniciar_sesion(palabras *save);

char **sopa, **copia, nom_sopa[15];
palabras *save;

int main(){
	
	int i, j, opc, opc2, I_sesion, S_matriz;
	
	save=malloc(sizeof(palabras)*10);
	
	sopa=malloc(sizeof(char*)*F);
	
	for(i=0; i<F; i++){
		
		sopa[i]=malloc(sizeof(char)*C);
		
	}
	
	copia=malloc(sizeof(char*)*F);
	
	for(i=0; i<F; i++){
		
		copia[i]=malloc(sizeof(char)*C);
		
	}
	
	do{
		
		opc=Menu();
		
		switch(opc){
			
			case 1:
				
				//printf("\nEn mantenimiento");
				
				if(I_sesion==1){
					
					printf("\nUsuario: %s\n", save[0].usuario);
					printf("\nHaz seleccionado una sopa de letras!\n");
					S_matriz=Numero_aleatorio();
					
				}
				else{
					
					printf("\n\nPrimero tienes que iniciar sesion!\n");
					
				}
			
			break;
			
			case 2:
				
				if(I_sesion==1){
					
					if(S_matriz==1){
						
						printf("\nEncuentra las palabras escondidas\n\n");
						printf("\nUsuario: %s\n\n", save[0].usuario);
						Busca_letras(sopa);
					}
					else{
						
						printf("Primero selecciona una sopa!!\n");
						
					}
					
					
				}
				else{
					
					printf("\nPrimero tienes que iniciar sesion!\n");
					
				}
			    
			break;
			
			case 3:
				
				//printf("\nEn mantenimiento\n");
				I_sesion=Iniciar_sesion(save);
			
			break;
			
			case 4:
				
				//printf("\nEn mantenimiento");
				
				 Registrarse(save);
			
			
			break;
			
			case 5:
				
				//printf("\nEn mantenimiento\n");
				
				Historial();
				
				 
			
			
			break;
			
			case 6:
				
				printf("\nSaliendo...");
			
			break;
			
			default:
				
				printf("\nOpcion incorrecta\n");
			
			
		}
		
		printf("\n");
		
	}while(opc!=6);
	
	
}

int Menu(){
	
	int op;
	
	printf("-------Sopa de letras--------");
	printf("\n\n1. Seleccionar una sopa de letras");
	printf("\n2. Empezar el juego");
	printf("\n3. Inciar sesion");
	printf("\n4. Registrarse");
	printf("\n5. Historial");
	printf("\n6. Salir del juego");
	printf("\n\nOpcion: ");
	scanf("%d", &op);
	
	return op;
}

void ImprimeSopa(char **sopa){
	
	int i, j, y;
	
	    printf("\n\nTema: %s\n\n", nom_sopa);
	
	    printf("      ");
	
	for(i=0; i<15; i++){
		
		if(i<8){
			
			printf("%d   ", i+1);
			
		}
		else{
			printf("%d  ", i+1);
		}
		
	}
	printf("\n");
	    
		printf("   ");
	
	for(i=0; i<64; i++){
		
		printf("_");
		
	}
	printf("\n\n");
	
    for(i=0; i<F; i++){
    	
    	if((i+1)<10)
    	   printf(" %d | ", i+1);
    	else printf("%d | ", i+1);
    	
    	for(j=0; j<C; j++){
    		
			printf(" %c  ", sopa[i][j]);
    		
		}
		printf(" |\n");
	}
	
	printf("   ");
	
	for(i=0; i<64; i++){
		
		printf("_");
		
	}
	printf("\n");
}

int Numero_aleatorio(){
	
	int num;
	
	srand(time(NULL));
	
	num=1+rand()%(3-1+1);
	
	Seleccion_palabras(save, num);
	
	Seleccionar_matriz(sopa, num);
	
	switch(num){
		
		case 1:
			
			strcpy(nom_sopa, "COMPUTACION");
			
		break;
		
		case 2:
			
			strcpy(nom_sopa, "PAISES");
			
		break;
		
		case 3:
			
			strcpy(nom_sopa, "ESPACIO");
			
		break;
	}
	
	return 1;
	
	
}

void Busca_letras(char **sopa){
	
	int numf, numc, i, j, cont=0, cont2=0;
	char letra, opc, palabra[F];
	
	restaura_matriz(sopa, copia);
	
	for(i=0; i<F; i++){
		
		palabra[i]='\0';
		
	}
	
	do{
		
		i=0;
	
	    do{
		
		    ImprimeSopa(sopa);
		
		
		    do{
		    	
		    	printf("\nEn que fila se encuentra la letra: ");
	            scanf("%d", &numf);
	            printf("\nEn que columna se encuentra la palabra: ");
	            scanf("%d", &numc);
		    	
		    	if((numf<1)||(numf>15)||(numc<1)||(numc>15)){
		    		
		    		printf("\nNumero de fila/columna incorrecto\n");
		    		
				}
		    	
			}while((numf<1)||(numf>15)||(numc<1)||(numc>15));
	
	        if(sopa[numf-1][numc-1]!='*'){
		
	    
		        letra=sopa[numf-1][numc-1];
	    
	            sopa[numf-1][numc-1]='*';
	    
	            palabra[i]=letra;
	            i++;
	    
	            printf("\nPalabra: ");
	    
	            for(j=0; j<strlen(palabra); j++){
	    	
	    	        printf("%c", palabra[j]);
	    	
		        }
		
	            printf("\n");
	    
	            do{
	            	
	            	printf("\nPresione E si desea salir del juego\n\nDesea agregar mas letras(S/N): ");
	                fflush(stdin);
		            scanf("%c", &opc);
		            
		            if((opc!='s')&&(opc!='S')&&(opc!='n')&&(opc!='N')&&(opc!='e')&&(opc!='E')){
		            	
		            	printf("\nError selecciona una opcion correcta\n");
		            	
					}
	            	
				}while((opc!='s')&&(opc!='S')&&(opc!='n')&&(opc!='N')&&(opc!='e')&&(opc!='E'));
		        printf("\n");
		
		        if((opc=='n')||(opc=='N')){
			        
			        cont2++;
			        cont=verificar_palabra(palabra, F, save, cont2);
			        
			        if(cont2<10){
			        	
			        	printf("\nLlevas %d palabras guardadas\n", cont2);
			        	
					}
			
		        }
	        
			}
	        else{
		
		        printf("\nLetra ya seleccionada!!\n\n");
		
	        }
		      
		      if((opc=='e')||(opc=='E')){
		      	
		      	printf("\nFinalizando...\n");
	    	
	    	    return;
		      
			  }
		      
	    }while((opc=='S')||(opc=='s'));
	
   }while(cont2!=X);
   
   Guardar_historial(save, cont);
   
   if(cont==10){
   	
      printf("\nFelicidades haz completado la sopa de letras!!\n");
   	
   }
   else{
   	
   	   printf("\nTe faltaron %d palabras\n", (10-cont));
   	
   }
	
}

int verificar_palabra(char palabra[], int tam, palabras *save, int conta2){
	
	int i, band, cont=0;
	
	band=0;
	
	if(conta2==1){
		
		for(i=0; i<10; i++){
			
			save[i].correctas=0;
			
		}
		
	}
	
	
	
	for(i=0; i<10; i++){
		
		if(strcmp(save[i].pal, palabra)==0){
			
			//printf("La palabra %s es correcta\n", palabra);
			
			save[i].correctas=1;
			
			//copia_matriz(sopa,copia);
		}
		
	}
	
	for(i=0; i<tam; i++){
			
			palabra[i]='\0';
			
		}
	
	if(conta2==X){
		
		for(i=0; i<10; i++){
		
		if(save[i].correctas==1){
			
			cont++;
			
		}
		
		//printf("%d ", save[i].correctas);
		
	    }
		
		printf("\nTienes correctas %d palabras de %d\n\n", cont, 10);
		
	}
	
	return cont;
	
}

void Seleccionar_matriz(char **sopa, int op){
    
    FILE *Arc;
    
    switch(op){
    	
    	case 1:
    	
		     Arc=fopen("sopa_de_letras.txt","r");
    
             if(Arc==NULL){
		
		        printf("Error: No se pudo crear el archivo");
		        return; //Salir del programa
	        }
			
    	break;
    	
    	case 2:
    		
    		Arc=fopen("sopa_de_letras2.txt","r");
    
             if(Arc==NULL){
		
		        printf("Error: No se pudo crear el archivo");
		        return; //Salir del programa
	        }
    		
    	
    	break;
    	
    	
    	case 3:
    		
    		Arc=fopen("sopa_de_letras3.txt","r");
    
             if(Arc==NULL){
		
		        printf("Error: No se pudo crear el archivo");
		        return; //Salir del programa
	        }
    		
    	break;
    	
	}
	
	Cargar_matriz(sopa, Arc);
   
   fclose(Arc);
	
}

void Cargar_matriz(char **sopa, FILE *Arc){
	
	int i, j, y;
	char aux, aux2[225];
	
	i=0;
	while(feof(Arc)==0){
	
	    aux = fgetc(Arc); //Va sacando caracter por caracter del fichero y lo guarda en aux
	
	    if((aux!='\n')&&(aux!=' ')){
		
		    aux2[i]=aux;
		    i++;
	
	    }
	
    }
	
	y=0;
	
	for(i=0; i<F; i++){
		
		for(j=0; j<C; j++){
			
			sopa[i][j]=aux2[y];
			y++;
		
	    }
   }
	
	copia_matriz(sopa,copia);
	
}

void copia_matriz(char **sopa, char **copia){
	
	int i, j;
	
	for(i=0; i<F; i++){
		
		for(j=0; j<C; j++){
			
			copia[i][j]=sopa[i][j];
		
	    }
   }
   
	
}

void restaura_matriz(char **sopa, char **copia){
	
	int i, j;
	
	for(i=0; i<F; i++){
		
		for(j=0; j<C; j++){
			
			sopa[i][j]=copia[i][j];
		
	    }
   }
	
}

void Seleccion_palabras(palabras *save, int op){
	
	FILE *Arc2;
	
	int i, j, y;
    char aux, aux2[30], aux3[30];
	
	switch(op){
    	
    	case 1:
    	
		     Arc2=fopen("palabras_sopa.txt","r");
    
             if(Arc2==NULL){
		
		        printf("Error: No se pudo crear el archivo");
		        return; //Salir del programa
	        }
			
    	break;
    	
    	case 2:
    		
    		Arc2=fopen("palabras_sopa2.txt","r");
    
             if(Arc2==NULL){
		
		        printf("Error: No se pudo crear el archivo");
		        return; //Salir del programa
	        }
    		
    	
    	break;
    	
    	
    	case 3:
    		
    		Arc2=fopen("palabras_sopa3.txt","r");
    
             if(Arc2==NULL){
		
		        printf("Error: No se pudo crear el archivo");
		        return; //Salir del programa
	        }
    		
    	break;
    	
	}
	i=0;
	y=0;
	while(feof(Arc2)==0){
	
	    aux = fgetc(Arc2); //Va sacando caracter por caracter del fichero y lo guarda en aux
		//printf("%c", aux);
		    
		if(aux!=' '){
	
			
			aux2[i]=aux;
		    i++;
			
			    	
		}
		else{
			
			if(aux==' '){
				
				for(j=0; j<strlen(aux2); j++){
				
				    aux3[j]=aux2[j];
				
			    }
		
		        strcpy(save[y].pal,aux3);
		        y++;
		    
		        for(j=0; j<30; j++){
				
				    aux3[j]='\0';
				
			    }
				
				for(j=0; j<30; j++){
				
				    aux2[j]='\0';
				
			    }
			    
			    i=0;
				
			}
			
		}
	
    }
    
    /*for(i=0; i<10; i++){
    	
    	printf("\n%s\n", save[i].pal);
	}*/
    
    fclose(Arc2);
	
}

void Registrarse(){
	
	FILE *sesion;
	char nom[15], pass[15], aux;
	int cont=0;
	
	sesion=fopen("Usuarios.txt", "r");
	
	while(feof(sesion)==0){
		
		
		aux=fgetc(sesion);
		
		if(aux=='\n'){
			
			cont++;
			
		}
		
	}
	
	fclose(sesion);
	
	if(cont<10){
	
	sesion=fopen("Usuarios.txt", "a");
	
	if(sesion==NULL){
		
		printf("\nNo se pudo abrir el archivo");
		
	}
	
	printf("\nEspacios ocupados (%d/%d)",cont, 10);
	
	printf("\nDame el Nombre de usuario: ");
	fflush(stdin);
	gets(nom);
		
	fputs(nom, sesion);
	fputc('\n', sesion);
	
	fclose(sesion);
	
	sesion=fopen("Passwords.txt", "a");
	
	if(sesion==NULL){
		
		printf("\nNo se pudo abrir el archivo");
		
	}
	
	printf("\nIngresa tu password: ");
	fflush(stdin);
	gets(pass);
		
	fputs(pass, sesion);
	fputc('\n', sesion);
	
	fclose(sesion);
    }
    else{
    	
    	printf("\nNo se puenden agregar mas usuarios\n");
	}
	
}

int Iniciar_sesion(palabras *save){
	
	FILE *login;
	
	int i, j, y, band, band2, confirmacion;
    char aux, name[20], pass[20], aux2[30], aux3[30];
    	
	login=fopen("Usuarios.txt","r");
    
    if(login==NULL){
		
		printf("Error: No se pudo crear el archivo");
		return; //Salir del programa
	       
	}
	i=0;
	y=0;
	while(feof(login)==0){
	
	    aux = fgetc(login); //Va sacando caracter por caracter del fichero y lo guarda en aux
		//printf("%c", aux);
		    
		if(aux!='\n'){
	
			
			aux2[i]=aux;
		    i++;
			
			    	
		}
		else{
			
			if(aux=='\n'){
				
				for(j=0; j<strlen(aux2); j++){
				
				    aux3[j]=aux2[j];
				
			    }
		
		        strcpy(save[y].login,aux3);
		        y++;
		    
		        for(j=0; j<30; j++){
				
				    aux3[j]='\0';
				
			    }
				
				for(j=0; j<30; j++){
				
				    aux2[j]='\0';
				
			    }
			    
			    i=0;
				
			}
			
		}
	
    }
    
    fclose(login);
	
	login=fopen("Passwords.txt","r");
    
    if(login==NULL){
		
		printf("Error: No se pudo crear el archivo");
		return; //Salir del programa
	       
	}
	i=0;
	y=0;
	while(feof(login)==0){
	
	    aux = fgetc(login); //Va sacando caracter por caracter del fichero y lo guarda en aux
		//printf("%c", aux);
		    
		if(aux!='\n'){
	
			
			aux2[i]=aux;
		    i++;
			
			    	
		}
		else{
			
			if(aux=='\n'){
				
				for(j=0; j<strlen(aux2); j++){
				
				    aux3[j]=aux2[j];
				
			    }
		
		        strcpy(save[y].pass,aux3);
		        y++;
		    
		        for(j=0; j<30; j++){
				
				    aux3[j]='\0';
				
			    }
				
				for(j=0; j<30; j++){
				
				    aux2[j]='\0';
				
			    }
			    
			    i=0;
				
			}
			
		}
	
    }
    
    fclose(login);
    
    printf("\nUsuario: ");
    fflush(stdin);
    gets(name);
    
    printf("Password: ");
    fflush(stdin);
    gets(pass);
    
    band=0;
    band2=0;
    confirmacion=0;
    
    for(i=0; i<10; i++){
    	
    	if(strcmp(save[i].login, name)==0){
    		
    		if(strcmp(save[i].pass, pass)==0){
    			
    			printf("\nHaz iniciado sesion correctamente\n");
    			confirmacion=1;
    			
    			strcpy(save[0].usuario, save[i].login);
    			
			}
			else{
				
				band2++;
			}
    		
		}
		else{
			
			band++;
			
		}
    	
	}
	
//	printf("%d %d", band, band2);
	
	if((band==10)||(band2==1)){
		
		printf("\nError no se ha encontrado el usuario/contrasena");
		
	}
	
	return confirmacion;
}

void Guardar_historial(palabras *save, int conta){
	
	FILE *h;
	
	h=fopen("Historial.txt", "a");
	
	if(h==NULL){
		
		printf("\nNo se pudo abrir el archivo\n");
		
	}
	
	fputs(save[0].usuario, h);
	fputs(" ", h);
	fprintf(h, "%d", conta);
	fputc('\n', h);
	
	fclose(h);
	
}

void Historial(){
	
	FILE *h;
	char aux, nom[15];
	int score, i, cont=0;
	
	h=fopen("Historial.txt", "r");
	
	if(h==NULL){
		
		printf("\nNo se pudo abrir el archivo\n");
		
	}
	i=0;
	while(feof(h)==0){
		
		fscanf(h,"%s %d", &nom ,&score);
		
		aux=fgetc(h);
		
		if(aux!='\n'){
			
			printf("\n\nUsuario   \t  score   ");
		    printf("\n\n %s       \t   %d     ", nom, score);
			
		}
		
	}
	
	fclose(h);
	
}
