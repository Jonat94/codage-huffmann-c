#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include "huffman.h"


struct node_t pool[256] = {0}; //Création de 255 noeud vide en pool
node qqq[255], *q = qqq - 1;
int n_nodes = 0, qend = 1;
char *code[255] = {0};

/* Initialisation d'un noeud du pool à partir d'une fréquence et d'un caractère ou par association de deux noeuds déja créés*/
node new_node(int freq, char c, node a, node b)
{
    n_nodes++;
	node n = pool + n_nodes;
	if (freq)
    {
        n->c = c;
        n->freq = freq;
    }
	else
    {
		n->left = a;
        n->right = b;
		n->freq = a->freq + b->freq;
	}
	return n;
}

/* classement par ordre croissant de fréquence (tri par insertion)*/
void qinsert(node n)
{
	int j=qend;
    qend++;
    while(j>=2)
    {
        if(q[j-1]->freq <= n->freq)
        {
            //inserer à la fin
            q[j] = n;
            break;
        }
        else
        {
            //décalage à gauche
            q[j]=q[j-1];
            j--;
        }
    }
    if(j==1)
        q[j] = n;
}



/* retire le premier élément de la liste puis décale tous les autres à gauche.*/
node qremove()
{
	int l=1;
	node n = q[1];
    
	if (qend < 2) return 0;
	qend--;
	
    while ( l <= qend )
    {
        q[l] = q[l+1];
        l++;
	}
	return n;
}

/* Parcours de l'arbre en recursif pour construire le code binaire des lettres */
void build_code(node n, char *s, int len)
{
    if (n->c)
    {
		s[len] = 0;
	    code[n->c]=malloc(len);
		strcpy(code[n->c],s);
	}
    else
    {
        s[len] = '0';
        build_code(n->left,  s, len + 1);
        
        s[len] = '1';
        build_code(n->right, s, len + 1);
    }
}

/* Créé un fichier  de clé d'encodage contenent l'occurence des lettres */
void writeKey(const char *s)
{
    int freq[128] = {0};
    FILE *f = fopen("huffkey.txt", "w");
    if (f == NULL)
    {
        printf("Error opening file!\n");
    }
    
    while (*s) freq[(int)*s++]++;
    
    for(int i=0;i<128;i++)
    {
        if(freq[i])
            fprintf(f,"%d:%d\n",i,freq[i]);
    }
    fclose(f);
}

/* Création du code de codage en fonction du flux à encoder*/
void init(const char *s)
{
	int i, freq[128] = {0};
	char c[16];
    
	/* compte les occurences de chaques caractères */
	while (*s) freq[(int)*s++]++;
    
	/* Création des noeuds pour chaque caractères  */
	for (i = 0; i < 128; i++)
		if (freq[i]) qinsert(new_node(freq[i], i, 0, 0));
	
    /* hierarchisation des noeuds en arbre binaires par regroupement des deux
     plus basses frequence jusqu'a à l'obtention d'un unique noeud racine */
	while (qend > 2) {
		qinsert(new_node(0, 0, qremove(), qremove()));
	}
    
    /*Extraction du code de chaque caractères en parcourant l'arbre*/
	build_code(q[1], c, 0);
}

/*Associe chaque caractères de la chaine s à son code binaire*/
void encode(const char *s, char *out)
{
	while (*s) {
		strcpy(out, code[*s]);
		out += strlen(code[*s++]);
	}
}

/*Parcours le flux binaire en descendant l'arbre jusqu'a à tombé sur un carctère ouis repars du haut de l'arbre.*/
void decode(const char *s, node t)
{
	node n = t;
    int i=0;
	while (*s) {
		if (*s++ == '0')
            n = n->left;
		else
            n = n->right;
        
		if (n->c)
        {
            putchar(n->c);
            n = t;
            i++;
        }
	}
	putchar('\n');
    printf("Nombre de caractères décodés:%d\n",i);
}

/*Converti un tableau de charactère '0' et '1' en flux binairen(compression)*/
void binaryConvert(const char *buf, char* binstr)
{
    char word[9] = {0};
    int j=0;
    while(*buf)
    {
        int asciiCode = 0;
        strncpy(word,buf, 8);
        buf+=8;
        word[8]=0;
        for(int i=7;i>=0;i--)
        {
            if(word[i]=='1')
            {
                asciiCode += pow(2,7-i);
                //printf("%d\n",asciiCode);
            }
        }
        //printf("%s\n",word);
        binstr[j]=asciiCode;
        //printf("%d\n",binstr[j]);
        j++;
    }
    binstr[j]=0;
}

/*Transforme un flux binaire en tableau de caractères '0' et '1'  */
void stringConvert( const char* binstr, char *buf, int length )
{
    unsigned char word,maskedword;
  
    while(length >= 8)
    {
        word = *binstr;
        binstr++;
        for(int i=0;i<8  ;i++)
        {
            maskedword = word & 0x80;
            if(maskedword == 0x80)
                *buf='1';
            else
                *buf='0';
            buf++;
            word = word << 1;
            length--;
        }
    }
    word = *binstr;
    
    while( length > 0 )
    {
        maskedword = word & 0x80; // masque 7bit de word sauf le bit de poids fotrs (gauche)
        if( maskedword == 0x80 )
            *buf = '1';
        else
            *buf = '0';
        buf++;
        word = word << 1; //décallage à gauche
        length--;
    }
}

/*Supprime l'arbre et le code binaire*/
void clearData(void)
{
    
    n_nodes = 0, qend = 1;
    
    for( int i = 0; i < 255; i++ )
    {
        q[i] = 0;
        code[i] = 0;
    }
    q = qqq - 1;
}

/*Construit l'arbre à partir du fichier des fréquences d'apparition*/
void buildTree(void)
{
    int freq[128] = {0};
    char line[50], car[10];
    char * pline;
    static int t = 0; // utilisé pour fair un traitement altérné dans la boucle (code lettre/frequence) .
    
    FILE *f = fopen("huffkey.txt", "r");
    if (f == NULL)
    {
        printf("Error opening file!\n");
        exit(1);
    }
    
    while(fgets(line, 50, f)!=NULL)
    {
        pline = line;
        int i=0;
        int occ,lettre;
        while(*pline)
        {
            if(*pline!=':' && *pline!='\n')
            {
                car[i] = *pline;
                i++;
            }
            else
            {
                car[i]=0;
                i=0;
                t ^= 1;
                if(t) lettre = atoi(car);
                else occ = atoi(car);
            }
            
            pline++;
        }
        freq[lettre]=occ;
    }
    fclose(f);
    /* Création des noeuds pour chaque caractères  */
	for (int i = 0; i < 128; i++)
		if (freq[i]) qinsert(new_node(freq[i], i, 0, 0));
	
    /* hierarchisation des noeuds en arbre binaires par regroupement des deux
     plus basses frequence jusqu'a à l'obtention d'un unique noeud racine */
	while (qend > 2) {
		qinsert(new_node(0, 0, qremove(), qremove()));
	}
}


/*Encode à le fichier huffin.txt et huffcomp.txt et huffkey.txt*/
void writeText(void)
{
    char str[50000] = {0};
    char buf[50000] = {0};
    char binstr[50000] = {0};
    char c;
    int i=0;
    
    /*LECTURE DU FICHIER SOURCE*/
    
    FILE *f = fopen("huffin.txt", "r");
    if (f == NULL)
    {
        printf("Error opening file!\n");
        exit(1);
    }
    
    while((c=fgetc(f))!=EOF)
    {
        str[i]=c;
        i++;
    }
    fclose(f);
    printf("Texte à encoder :\n");
    printf("%s\nNombre de caractères à coder:%d\n\n",str,i);
    
	init(str);
    writeKey(str);
    printf("Codes binaire pour chaque caractères utilisés :\n");
	for (int i = 0; i < 128; i++)
		if (code[i]) printf("'%c': %s\n", i, code[i]);
    
	encode(str, buf);
	printf("\nformat encodé : \n%s\nTaille=%zdbits : %ld octets\n\n", buf, strlen(buf) , strlen(buf)/8 );
    binaryConvert(buf,binstr);
    
    /*CREATION FICHIER ENCODé*/
    
    f = fopen("huffcomp.txt", "w");
    if (f == NULL)
    {
        printf("Error opening file!\n");
        exit(1);
    }
    fprintf(f, "%zd\n", strlen(buf));
    
    printf("format compressé (hexa) :\n");
    char * pBinstr = binstr;
    for(int i=0; i <= strlen(buf)/8;i++)
    {
        printf( "%x", (unsigned char) *pBinstr);
        fputc( *pBinstr, f );
        pBinstr++;
    }
    printf("\n\n");
    fclose(f);
    
    //printf("Format compressé (binaire) :\n%s\nTaille=%zdoctets\n",binstr, strlen(binstr));
}

/*décode le fichier huffcomp.txt*/
void readText(void)
{
    char binstrout[50000] = {0};
    char buf2[50000];
    char c;
    
    FILE *f=fopen("huffcomp.txt","rt");
    if (f == NULL)
    {
        printf("Error opening file!\n");
        exit(1);
    }
    
    char feedLength[8]={0};
    fgets(feedLength,255, f);
    printf("feedLength=%s\n",feedLength);
    
    int i=0;
    while(i < (atoi(feedLength)/8+1) )
    {
        c=fgetc(f);
        binstrout[i]=c;
        i++;
    }
    fclose(f);
    
    /*Conversion du flux binaire en chaine de caractères*/
    stringConvert(binstrout,buf2,atoi(feedLength));
    
	printf("\nFormat décodé : \n");
	decode(buf2, q[1]);
    
}

int main(void)
{
    
    /*ENCODAGE FICHIER huffin.txt*/
    writeText();
    
    /*SUPRESSION ET CREATION DE L ARBRE A PARTIR DE LA CLE*/
    clearData();
    buildTree();
    
    /*DECODAGE FICHIER huffcomp.txt*/
    readText();
    
	return 0;
}