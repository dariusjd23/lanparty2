#include<stdio.h>
#include<stdlib.h>
#include<string.h>

typedef struct Player {
    char* firstName;
    char* secondName;
    int points;
} player;

typedef struct Echipa {
    char* NumEchipa;  
    int NumPlayer;
    player* players;
    float PctEchipa;
    struct Echipa* next;
} Echipa;

Echipa* creeaza_echipa(char* num_echipa, int nr_players) {
    Echipa* echipa_noua=(Echipa*)malloc(sizeof(Echipa));
    echipa_noua->NumEchipa=(char*)malloc((strlen(num_echipa)+1)* sizeof(char)); 
    strcpy(echipa_noua->NumEchipa, num_echipa);
    echipa_noua->NumPlayer=nr_players;
    echipa_noua->players=(player*)malloc(nr_players*sizeof(player));
    echipa_noua->PctEchipa=0.0;
    echipa_noua->next=NULL;
    return echipa_noua;
}

typedef struct MeciSimulat {
    Echipa* echipa1;
    Echipa* echipa2;
} MeciSimulat;

typedef struct NodMeci {
    MeciSimulat* meci;
    struct NodMeci* next;
} NodMeci;

typedef struct CoadaMeciuri {
    NodMeci* front; 
    NodMeci* rear; 
} CoadaMeciuri;

typedef struct StivaEchipe {
    Echipa* echipa;
    struct StivaEchipe* next;
} StivaEchipe;


typedef struct Arborebinar {
    char* NumEchipa;
    float PctEchipa;
    struct Arborebinar* left;
    struct Arborebinar* right;
} Arborebinar;

Arborebinar* creeazaNodArbore(char* nume, float punctaj) {
    Arborebinar* nodNou = (Arborebinar*)malloc(sizeof(Arborebinar));
    nodNou->NumEchipa = (char*)malloc((strlen(nume) + 1) * sizeof(char)); 
    strcpy(nodNou->NumEchipa, nume);
    nodNou->PctEchipa = punctaj;
    nodNou->left = NULL;
    nodNou->right = NULL;
    return nodNou;
}

Arborebinar* inserareArbore(Arborebinar* root, char* nume, float punctaj) {
    if (root == NULL) {
        return creeazaNodArbore(nume, punctaj);
    }
    if (punctaj < root->PctEchipa)
     {
        root->left = inserareArbore(root->left, nume, punctaj);
    } 
    else if (punctaj > root->PctEchipa) 
    {
        root->right = inserareArbore(root->right, nume, punctaj);
    } else 
    {
        if (strcmp(nume, root->NumEchipa) < 0) 
        {
            root->left = inserareArbore(root->left, nume, punctaj);
        } 
        else 
        {
            root->right = inserareArbore(root->right, nume, punctaj);
        }
    }
    return root;
}

void afisareDescrescatorArbore(Arborebinar* root, FILE* file_out) 
{
    if (root != NULL) 
    {
        afisareDescrescatorArbore(root->right, file_out);
        fprintf(file_out, "%-34s-  %.2f\n", root->NumEchipa, root->PctEchipa);
        afisareDescrescatorArbore(root->left, file_out);
    }
}

void elibereaza(Arborebinar* root) 
{
    if (root != NULL) 
    {
        elibereaza(root->left);
        elibereaza(root->right);
        free(root->NumEchipa);
        free(root);
    }
}


CoadaMeciuri* creeazaCoada() 
{
    CoadaMeciuri* coada = (CoadaMeciuri*)malloc(sizeof(CoadaMeciuri));
    coada->front = NULL;
    coada->rear = NULL;
    return coada;
}

int isEmpty(CoadaMeciuri* coada) 
{
    return (coada->front == NULL);
}

void enQueue(CoadaMeciuri* coada, MeciSimulat* meci) {
    NodMeci* nodNou = (NodMeci*)malloc(sizeof(NodMeci));
    nodNou->meci = meci;
    nodNou->next = NULL;
    if (coada->rear == NULL) {
        coada->front = nodNou;
        coada->rear = nodNou;
        return;
    } else {
        coada->rear->next = nodNou;
        coada->rear = nodNou;
    }
}

MeciSimulat* deQueue(CoadaMeciuri* coada) {
    if (coada->front == NULL)  return NULL;
    NodMeci* temp = coada->front;
    MeciSimulat* meci = temp->meci;
    coada->front = coada->front->next;
    if (coada->front == NULL)  coada->rear = NULL;
    free(temp);
    return meci;
}

int isStackEmpty(StivaEchipe* stiva) {
    return (stiva == NULL);
}

void push(StivaEchipe** stiva, Echipa* echipa) {
    StivaEchipe* nodNou = (StivaEchipe*)malloc(sizeof(StivaEchipe));
    nodNou->echipa = echipa;
    nodNou->next = *stiva;
    *stiva = nodNou;
}

Echipa* pop(StivaEchipe** stiva) {
    if (*stiva == NULL)  return NULL;
    StivaEchipe* temp = *stiva;
    Echipa* echipa = temp->echipa;
    *stiva = (*stiva)->next;
    free(temp);
    return echipa;
}

Echipa* addAtTheBegining(Echipa* head, Echipa* echipaNoua) {
    if(head==NULL) return echipaNoua;
    echipaNoua->next=head;
    return echipaNoua;
}

void elibereazaechipa(Echipa* echipa) {
    free(echipa->NumEchipa);
    for (int i=0;i<echipa->NumPlayer;i++) {
        free(echipa->players[i].firstName);
        free(echipa->players[i].secondName);
    }
    free(echipa->players);
    free(echipa);
}

void adaugaPunct(Echipa* echipa) {
    for(int i=0;i<echipa->NumPlayer;i++) {
        echipa->players[i].points += 1;
    }
    echipa->PctEchipa += 1.0f;
}

void taieechipeslabe(Echipa** head, int numarcurent, int numartinta) {
    while (numarcurent > numartinta) {
        float minim = (*head)->PctEchipa;
        Echipa* temp = (*head)->next;

        while (temp != NULL) {
            if (temp->PctEchipa < minim) {
                minim = temp->PctEchipa;
            }
            temp = temp->next;
        }
        Echipa* curent = *head;
        Echipa* anterior = NULL;
        while (curent != NULL) {
            if (curent->PctEchipa == minim) {
                if (anterior == NULL) {
                    *head = curent->next;
                } else {
                    anterior->next = curent->next;
                }
                elibereazaechipa(curent);
                numarcurent--; 
                break; 
            }
            anterior = curent;
            curent = curent->next;
        }
    }
}



int main(int argc, char *argv[]) {
    if(argc !=4) {
        printf("eroare! n-ai argumente corecte\n") ;
        return 1;
    }
    
    int cerinte[5] = {0};
    FILE *file_c = fopen(argv[1], "r");
    if (file_c != NULL) {
        for (int i = 0; i < 5; i++) {
            fscanf(file_c, "%d", &cerinte[i]);
        }
        fclose(file_c);
    }
    
    FILE *file_in=fopen(argv[2], "r");
    if(file_in==NULL) {
        printf("eroare deschidere fisier de intrare!\n");
        return 1;
    }
    FILE *file_out=fopen(argv[3],"w");
    if(file_out==NULL) {
        printf("eroare la deschiderea fisierului de iesire\n");
        fclose(file_in);
        return 1;
    }

    int numarechipe;
    fscanf(file_in,"%d",&numarechipe);
    fgetc(file_in);
    Echipa* head=NULL;

    for(int i=0;i<numarechipe;i++) {
        int nrplayers;
        fscanf(file_in,"%d", &nrplayers);
        fgetc(file_in);

        char numeechipa[256];
        fgets(numeechipa, 256, file_in);
        numeechipa[strcspn(numeechipa, "\r\n")]='\0';
        int len=strlen(numeechipa);
        while(len>0 && numeechipa[len-1]==' ') {
            numeechipa[len-1]='\0';
            len--;
        }

        Echipa* echipacurenta= creeaza_echipa(numeechipa,nrplayers);
        float sumapuncte=0;
        for(int j=0;j<nrplayers;j++) {
            char nume[100], prenume[100];
            int puncte;
            fscanf(file_in,"%s %s %d", nume, prenume, &puncte);
            echipacurenta->players[j].firstName=(char*)malloc((strlen(nume)+1)*sizeof(char));
            strcpy(echipacurenta->players[j].firstName, nume);

            echipacurenta->players[j].secondName=(char*)malloc((strlen(prenume)+1)*sizeof(char));
            strcpy(echipacurenta->players[j].secondName, prenume);
            echipacurenta->players[j].points=puncte;
            sumapuncte+=puncte;
        }
        echipacurenta->PctEchipa = sumapuncte / (float)nrplayers;
        head=addAtTheBegining(head,echipacurenta);
    }

    int puterealui2 = 1;
    while(puterealui2 * 2 <= numarechipe) {
        puterealui2 *= 2;
    }
    if(numarechipe > puterealui2) {
        taieechipeslabe(&head, numarechipe, puterealui2);
    }

    Echipa* afisare = head;
    while(afisare != NULL) {
        fprintf(file_out, "%s\n", afisare->NumEchipa);
        afisare = afisare->next;
    }

   if (cerinte[1] == 0) {
        Echipa* stergere = head;
        while(stergere != NULL) {
            Echipa* temporar = stergere;
            stergere = stergere->next;
            elibereazaechipa(temporar);
        }
        fclose(file_in);
        fclose(file_out);
        return 0;
    }

    CoadaMeciuri* coada = creeazaCoada();
    StivaEchipe* stiva = NULL;
    Arborebinar* radacinaArbore = NULL; 
    
    int numarRunda = 1;
    int echipeRamase = puterealui2; 

    Echipa* curent = head;
    while (curent != NULL && curent->next != NULL) {
        MeciSimulat* meciNou = (MeciSimulat*)malloc(sizeof(MeciSimulat));
        meciNou->echipa1 = curent;
        meciNou->echipa2 = curent->next;
        enQueue(coada, meciNou);
        curent = curent->next->next;
    }

    while (echipeRamase > 1) {
        
       
        if (echipeRamase == 8 && cerinte[2] == 1) {
            NodMeci* temp = coada->front;
            while (temp != NULL) {
               
                radacinaArbore = inserareArbore(radacinaArbore, temp->meci->echipa1->NumEchipa, temp->meci->echipa1->PctEchipa);
                radacinaArbore = inserareArbore(radacinaArbore, temp->meci->echipa2->NumEchipa, temp->meci->echipa2->PctEchipa);
                temp = temp->next;
            }
        }
        
        fprintf(file_out, "\n--- ROUND NO:%d\n", numarRunda);
        NodMeci* temp = coada->front;
        while (temp != NULL) {
            fprintf(file_out, "%-33s-%33s\n", temp->meci->echipa1->NumEchipa, temp->meci->echipa2->NumEchipa);
            temp = temp->next;
        }

        while (!isEmpty(coada)) {
            MeciSimulat* meciCurent = deQueue(coada);
            Echipa* echipaCastigatoare;
            Echipa* echipaPierzatoare;

            if (meciCurent->echipa1->PctEchipa > meciCurent->echipa2->PctEchipa) {
                echipaCastigatoare = meciCurent->echipa1;
                echipaPierzatoare = meciCurent->echipa2;
            } else {
                
                echipaCastigatoare = meciCurent->echipa2;
                echipaPierzatoare = meciCurent->echipa1;
            }

            adaugaPunct(echipaCastigatoare);
            push(&stiva, echipaCastigatoare); 
            
            elibereazaechipa(echipaPierzatoare); 
            free(meciCurent);
        }

        fprintf(file_out, "\nWINNERS OF ROUND NO:%d\n", numarRunda);
        
        while (!isStackEmpty(stiva)) {
            Echipa* e1 = pop(&stiva);
            fprintf(file_out, "%-34s-  %.2f\n", e1->NumEchipa, e1->PctEchipa);
            
            if (!isStackEmpty(stiva)) {
                Echipa* e2 = pop(&stiva);
                fprintf(file_out, "%-34s-  %.2f\n", e2->NumEchipa, e2->PctEchipa);
                
                MeciSimulat* meciNou = (MeciSimulat*)malloc(sizeof(MeciSimulat));
                meciNou->echipa1 = e1;
                meciNou->echipa2 = e2;
                enQueue(coada, meciNou);
            } else {
                elibereazaechipa(e1); 
            }
        }
        
        echipeRamase = echipeRamase / 2;
        numarRunda++;
    }


    if (cerinte[2] == 1) {
        fprintf(file_out, "\nTOP 8 TEAMS:\n");
        afisareDescrescatorArbore(radacinaArbore, file_out);
    }

    
    free(coada); 
    elibereaza(radacinaArbore);
    fclose(file_in);
    fclose(file_out);
    
    return 0;
}