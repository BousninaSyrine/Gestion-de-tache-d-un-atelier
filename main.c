#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//1/declaration des structures
typedef struct
{
    char code[30];
    int type;
    int duree;
    int nbop;
    int tabid[10];
}
tache;
typedef struct structNoeud
{
    tache T;
    struct structNoeud *suivant ;
} structNoeud;
typedef struct structNoeud  * NOEUD;
typedef struct
{
    NOEUD tete;
    int lg;
} structList;
typedef structList *LISTE;


void Saisir_Tache(tache * T)
{
    printf("code de la tache\n");
    scanf("%s",T->code);
    do
    {
        printf("type\n");
        scanf("%d",&T->type);
    }
    while(T->type <1 || T->type >5);
    printf("duree\n");
    scanf("%d",&T->duree);
    printf("nombre d'opeerateurs\n");
    scanf("%d",&T->nbop);
    for(int i=0 ; i<T->nbop; i++)
    {
        printf("operateur %d\n",i+1);
        scanf("%d",&T->tabid[i]);
    }
}
NOEUD creerNoeud(tache e)
{
    NOEUD p;
    p = (NOEUD)malloc(sizeof(structNoeud));
    if(p!=NULL)
    {
        p->T=e;
        p->suivant=NULL;
    }
    else printf("probleme d'espace\n");
    return p;
}
void Ajouter_Tache(LISTE L,tache T)
{
    NOEUD P =creerNoeud(T);
    if(L-> tete==NULL)
    {
        L->tete=P;
    }
    else
    {
        NOEUD N=L->tete;
        while(N->suivant!=NULL)
        {
            N =N->suivant;
        }

        N->suivant=P;
    }
    L->lg++;
}
void Afficher_Liste(LISTE L)
{
    NOEUD p=L->tete;
    while(p!=NULL)
    {
        printf("le code de la tache:%s est de type %d  \n",p->T.code,p->T.type);
        for(int i=0; i<p->T.nbop; i++)
        {
            printf("[%d]",p->T.tabid[i]);
        }
        p=p->suivant;


    }
}
int Duree_Tot(LISTE L)
{
    int tot=0;
    NOEUD p=L->tete;
    for(int i=0; i<L->lg; i++)
    {
        tot+=p->T.duree;
        p=p->suivant;
    }
    return tot;
}
NOEUD Recherche(NOEUD p,int type)
{
    if(p==NULL)
        return NULL;
    if(p->T.type==type)
    {
        return p;
    }
    return Recherche(p->suivant,type);

}

LISTE Inserer_Tache( LISTE L,tache T)
{
    NOEUD N=creerNoeud(T);

    if(L==NULL || L->tete==NULL)
        L->tete=N;
    L->lg++;
    return L;
    if (L->tete->T.type==T.type)
    {
        N->suivant=L->tete;
        L->tete=N;
        L->lg++;
        return L;
    }
    NOEUD P=L->tete;
    NOEUD c=L->tete->suivant;
    while(c!=NULL)
    {
        if(c->T.type==T.type)
        {
            N->suivant=c;
            P->suivant=N;
            L->lg++;
            return L;
        }
        P =c;
        c=c->suivant;
    }
    P->suivant=N;
    L->lg++;
    return L;
    void Ajouter_Op(LISTE L,char code[], int id)
    {
        NOEUD p=L->tete;
        while(p!=NULL)
        {
            if(strcmp(p->T.code,code)==0)
            {
                if(p->T.nbop>= 10)
                {
                    printf(" impossible maximum atteint\n");
                    return;

                }
                for(int i=0; i<p->T.nbop; i++)
                {
                    if(p->T.tabid[i]==id)
                    {
                        printf("l operateur %d est deja affecte a cette tache \n",id);
                        return;
                    }

                }
            }
            p->T.tabid[p->T.nbop]=id;
            p->T.nbop++;
            printf("operateur %d ajoute avec succes a la tacje %s\n",id,code);
            return;

        }
        p=p->suivant;
        printf("tache avec le code %s introuvable\n,code");

    }

}
LISTE Supprimer_Taches_Type(LISTE L, int type)
{
    NOEUD p=L->tete;
    NOEUD c=NULL;
    while(p!=NULL)
    {
        if(p->T.type==type)
        {
            if(p==L->tete)
            {
                L->tete=p->suivant;
                free(p);
                p=L->tete;
            }
            else
            {
                c->suivant=p->suivant;
                free(p);
                p=c->suivant;
            }
            L->lg--;
        }
        else
        {
            c=p;
            p=p->suivant;

        }
    }
    return L;
}
void Remplacer_Operateur(LISTE L, int ancien_id, int nouveau_id)
{
    NOEUD p=L->tete;
    while(p!=NULL)
    {
        for(int i=0; i<p->T.nbop; i++)
        {
            if(p->T.tabid[i]==ancien_id)
            {
                p->T.tabid[i]=nouveau_id;
                printf("remplacement effectue dans la tache %s\n",p->T.code);

            }
        }
        p=p->suivant;
    }

}
LISTE Trier_Liste_Duree(LISTE L)
{NOEUD x,y;
for(x=L->tete;x!=NULL;x=x->suivant){
    for(y=x->suivant;y!=NULL;y=y->suivant){
        if(x->T.type==y->T.type && x->T.duree<y->T.duree){
            tache aux;
            aux=x->T;
            x->T=y->T;
            y->T=aux;

        }
    }
}
return L;

}
int Calculer_Duree_Op(LISTE L, int id){
int duree_cumulee;
NOEUD c=L->tete;
while(c!=NULL){
    for(int i=0;i<c->T.nbop;i++){
        if(c->T.tabid[i]==id){
            duree_cumulee+=c->T.duree;
            break;
        }
    }c=c->suivant;
}
return duree_cumulee;

}
int Verifier_Sequence(Liste L, int id, int Seq[], int n){




}
int main()
{
    tache T,e;
    LISTE L=malloc(sizeof(structList));
    L->tete=NULL;
    L->lg=0;
    printf("veuillez saisir la tache a ajouter\n");
    Saisir_Tache(&T);
    Ajouter_Tache(L,T);
    Afficher_Liste(L);
    printf("test insertion\n");
    Saisir_Tache(&e);
    L=Inserer_Tache(L,e);
    printf("affichage\n");
    Afficher_Liste(L);
    printf("la duree totale %d\n",Duree_Tot(L));
    printf("test ajout op");
    char code[30];
    int id;
    printf("entrer le code de la tache");
    scanf("%s",code);
    printf("entrer l id de l op a ajouter");
    scanf("%d",id);


}
