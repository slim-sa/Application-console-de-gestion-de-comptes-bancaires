#include <stdio.h>
#include <stdlib.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int idClient;
    char nom[30];
    char prenom[30];
    char telephone[20];
} client;

typedef struct {
    int idCompte;
    int idClient;
    float solde;
} compte;

typedef struct {
    int idTransaction;
    char type[20];
    int idCompteSource;
    int idCompteDestination;
    float montant;
    char date[20];
} transaction;

int incrementid(char *nom) {
    FILE *f;
    int id = 0;
    int idLu;
    char ligne[100];

    f = fopen(nom, "r");

    if (f != NULL) {
        while (fgets(ligne, 100, f) != NULL) {
            if (sscanf(ligne, "id client : %d", &idLu) == 1) {
                if (idLu > id) {
                    id = idLu;
                }
            }
        }
        fclose(f);
    }

    return id + 1;
}
int incrementidtransaction(char *nom) {
    FILE *f;
    int id = 0;
    int idLu;
    char ligne[200];

    f = fopen(nom, "r");

    if (f != NULL) {
        while (fgets(ligne, 200, f) != NULL) {
            if (sscanf(ligne, "ID transaction : %d", &idLu) == 1) {
                if (idLu > id) {
                    id = idLu;
                }
            }
        }
        fclose(f);
    }

    return id + 1;
}

client* ajouterclient(client* cl, compte* com) {

    printf("entrer les donnees necessaires pour le compte du client\n");

    cl = malloc(1 * sizeof(client));
    com = malloc(1 * sizeof(compte));

    if (cl == NULL || com == NULL) {
        printf("Erreur d'allocation memoire\n");
        free(cl);
        free(com);
        return NULL;
    }

    int id;
    id = incrementid("client.txt");

    printf("entrer le nom du client : \n");
    scanf("%29s", cl->nom);

    printf("entrer le prenom du client : \n");
    scanf("%29s", cl->prenom);

    printf("entrer le telephone du client : \n");
    scanf("%19s", cl->telephone);

    int id2;
    id2 = id ;

    printf("entrer le solde du client : \n");
    scanf("%f", &com->solde);

    FILE *f = fopen("client.txt", "a");
    fseek(f, 0, SEEK_END);

    if (ftell(f) > 0) {
    fseek(f, -1, SEEK_END);

    char dernier;
    dernier = fgetc(f);

    if (dernier != '\n') {
        fseek(f, 0, SEEK_END);
        fprintf(f, "\n");
    }
   }

    if (f == NULL) {
        printf("erreur dans l'ouverture du fichier\n");
        free(cl);
        free(com);
        return NULL;
    }

    fprintf(f, "id client : %d, nom : %s, prenom : %s, telephone : %s, id compte : %d, solde : %012.2f\n",
            id, cl->nom, cl->prenom, cl->telephone, id2, com->solde);

    fclose(f);

    free(cl);
    free(com);

    return NULL;
}
void afficherclient(char *nom) {

    int idclient;
    char nomc[100];
    char prenom[100];
    char telephone[50];
    int idcompte;
    float solde;
    char ligne[200];

    FILE *f = fopen(nom, "r");

    if (f == NULL) {
        printf("Erreur d'ouverture du fichier\n");
        return;
    }

    while (fgets(ligne, 200, f) != NULL) {

        if (sscanf(ligne,
           "id client : %d, nom : %99[^,], prenom : %99[^,], telephone : %49[^,], id compte : %d, solde : %f",
           &idclient, nomc, prenom, telephone, &idcompte, &solde) == 6) {

            printf("ID client : %d\n", idclient);
            printf("Nom : %s\n", nomc);
            printf("Prenom : %s\n", prenom);
            printf("Telephone : %s\n", telephone);
            printf("ID compte : %d\n", idcompte);
            printf("Solde : %.2f\n", solde);

            printf("-------------------------\n");
        }
    }

    fclose(f);
}


void effectuerundepot(int id) {

    char date[20];
    char type[50] = "depot";
    int idtransaction;
    int idClient, idCompte;
    float solde, montant;
    char ligne[200];
    char nom[100], prenom[100], telephone[100];
    long position;
    int trouve = 0;

    FILE *f = fopen("client.txt", "r+b");

    if (f == NULL) {
        printf("Erreur d'ouverture du fichier\n");
        return;
    }

    while (1) {

        position = ftell(f);

        if (fgets(ligne, 200, f) == NULL) {
            break;
        }

        if (sscanf(ligne,
            "id client : %d, nom : %99[^,], prenom : %99[^,], telephone : %99[^,], id compte : %d, solde : %f",
            &idClient, nom, prenom, telephone, &idCompte, &solde) == 6) {

            if (idCompte == id) {

                printf("Entrer le montant que vous voulez deposer\n");
                scanf("%f", &montant);

                if (montant <= 0) {
                    printf("Montant invalide\n");
                    fclose(f);
                    return;
                }

                solde = solde + montant;

                char *p = strstr(ligne, "solde : ");

                if (p != NULL) {

                    position += (p - ligne) + strlen("solde : ");

                    fseek(f, position, SEEK_SET);

                    fprintf(f, "%012.2f", solde);

                    fflush(f);

                    trouve = 1;
                }

                break;
            }
        }
    }

    fclose(f);

    if (trouve == 0) {
        printf("Compte introuvable\n");
        return;
    }

    int compte_source = id;
    int compte_destination = id;

    idtransaction = incrementidtransaction("transaction.txt");

    printf("Entrer la date de cette transaction\n");
    scanf("%19s", date);

    f = fopen("transaction.txt", "a");

    if (f == NULL) {
        printf("Erreur d'ouverture du fichier\n");
        return;
    }

    fprintf(f,
        "ID transaction : %d, Type : %s, ID compte source : %d, ID compte destination : %d, Montant : %.2f, Date : %s\n",
        idtransaction, type, compte_source,
        compte_destination, montant, date);

    fclose(f);

    printf("Depot effectue avec succes\n");
}
//-------------------------------
void effectuerunretrait(int id) {
    char date[20];
    char type[50] = "retrait";
    int idtransaction;
    int idClient, idCompte;
    float solde, retrait;
    char ligne[200];
    char nom[100], prenom[100], telephone[100];
    long position;
    int trouve = 0;

    FILE *f = fopen("client.txt", "r+b");

    if (f == NULL) {
        printf("Erreur d'ouverture du fichier\n");
        return;
    }

    while (1) {
        position = ftell(f);

        if (fgets(ligne, 200, f) == NULL) {
            break;
        }

        if (sscanf(ligne,
            "id client : %d, nom : %99[^,], prenom : %99[^,], telephone : %99[^,], id compte : %d, solde : %f",
            &idClient, nom, prenom, telephone, &idCompte, &solde) == 6) {

            if (idCompte == id) {
                trouve = 1;

                printf("Entrer le montant que vous voulez retirer : ");
                scanf("%f", &retrait);

                if (retrait <= 0) {
                    printf("Montant invalide\n");
                    fclose(f);
                    return;
                }

                if (retrait > solde) {
                    printf("Votre solde est insuffisant\n");
                    fclose(f);
                    return;
                }

                solde = solde - retrait;

                char *p = strstr(ligne, "solde : ");

                if (p != NULL) {
                    position += (p - ligne) + strlen("solde : ");

                    fseek(f, position, SEEK_SET);
                    fprintf(f, "%012.2f", solde);
                    fflush(f);
                }

                break;
            }
        }
    }

    fclose(f);

    if (trouve == 0) {
        printf("Compte introuvable\n");
        return;
    }

    idtransaction = incrementidtransaction("transaction.txt");

    printf("Entrer la date de cette transaction : ");
    scanf("%19s", date);

    FILE *t = fopen("transaction.txt", "a");

    if (t == NULL) {
        printf("Erreur d'ouverture du fichier transaction\n");
        return;
    }

    fprintf(t,
        "ID transaction : %d, Type : %s, ID compte source : %d, ID compte destination : %d, Montant : %.2f, Date : %s\n",
        idtransaction, type, id, id, retrait, date);

    fclose(t);

    printf("Retrait effectue avec succes\n");
}


void effectuertransfert(int idcomptesource, int idcomptedestination) {

    int idClient, idCompte;
    float solde, montant;
    char ligne[200];
    char nom[100], prenom[100], telephone[100];
    char date[20];
    char type[50] = "transfert";

    long position;
    long position_source = -1;
    long position_destination = -1;

    float solde_source = 0;
    float solde_destination = 0;

    int trouve_source = 0;
    int trouve_destination = 0;
    int idtransaction;

    if (idcomptesource == idcomptedestination) {
        printf("Impossible de transferer vers le meme compte\n");
        return;
    }

    printf("Entrer le montant que vous voulez envoyer : ");
    scanf("%f", &montant);

    if (montant <= 0) {
        printf("Montant invalide\n");
        return;
    }

    FILE *f = fopen("client.txt", "r+b");

    if (f == NULL) {
        printf("Erreur d'ouverture du fichier\n");
        return;
    }


    while (1) {

        position = ftell(f);

        if (fgets(ligne, 200, f) == NULL) {
            break;
        }

        if (sscanf(ligne,
            "id client : %d, nom : %99[^,], prenom : %99[^,], telephone : %99[^,], id compte : %d, solde : %f",
            &idClient, nom, prenom, telephone, &idCompte, &solde) == 6) {

            char *p = strstr(ligne, "solde : ");

            if (p != NULL) {

                long position_solde = position + (p - ligne) + strlen("solde : ");

                if (idCompte == idcomptesource) {
                    solde_source = solde;
                    position_source = position_solde;
                    trouve_source = 1;
                }

                if (idCompte == idcomptedestination) {
                    solde_destination = solde;
                    position_destination = position_solde;
                    trouve_destination = 1;
                }
            }
        }
    }


    if (trouve_source == 0) {
        printf("Compte source introuvable\n");
        fclose(f);
        return;
    }

    if (trouve_destination == 0) {
        printf("Compte destination introuvable\n");
        fclose(f);
        return;
    }



    if (montant > solde_source) {
        printf("Votre solde est insuffisant pour envoyer de l'argent\n");
        fclose(f);
        return;
    }



    solde_source = solde_source - montant;

    fseek(f, position_source, SEEK_SET);
    fprintf(f, "%012.2f", solde_source);


    solde_destination = solde_destination + montant;

    fseek(f, position_destination, SEEK_SET);
    fprintf(f, "%012.2f", solde_destination);

    fclose(f);



    idtransaction = incrementidtransaction("transaction.txt");

    printf("Entrer la date de cette transaction : ");
    scanf("%19s", date);

    FILE *t = fopen("transaction.txt", "a");

    if (t == NULL) {
        printf("Erreur d'ouverture du fichier transaction\n");
        return;
    }

    fprintf(t,
        "ID transaction : %d, Type : %s, ID compte source : %d, ID compte destination : %d, Montant : %.2f, Date : %s\n",
        idtransaction, type, idcomptesource, idcomptedestination, montant, date);

    fclose(t);

    printf("Transfert effectue avec succes\n");
}



int rechercherCompte(FILE *f, int id, char ligne[]) {
    int idLu;

    if (fgets(ligne, 200, f) == NULL) {
        return 0;
    }

    if (sscanf(ligne, "id client : %d", &idLu) == 1) {
        if (idLu == id) {
            return 1;
        }
    }

    return rechercherCompte(f, id, ligne);
}


void afficherHistorique(FILE *f) {
    char ligne[200];

    if (fgets(ligne, 200, f) != NULL) {
        printf("%s", ligne);
        afficherHistorique(f);
    }
}




void afficherStatistiques(FILE *f) {
    char ligne[200];
    compte *tab = NULL;
    compte tmp;
    int n = 0, i, j;

    // 1. mettre les comptes dans un tableau dynamique
    while (fgets(ligne, 200, f) != NULL) {
        char *p = strstr(ligne, "solde : ");
        if (p != NULL) {
            tab = realloc(tab, (n + 1) * sizeof(compte));
            if (tab == NULL) {
                printf("Erreur d'allocation memoire\n");
                return;
            }
            sscanf(ligne, "id client : %d", &tab[n].idCompte);
            sscanf(p, "solde : %f", &tab[n].solde);
            n++;
        }
    }

    // 2. trier du plus grand solde au plus petit
    for (i = 0; i < n; i++) {
        for (j = i + 1; j < n; j++) {
            if (tab[j].solde > tab[i].solde) {
                tmp = tab[i];
                tab[i] = tab[j];
                tab[j] = tmp;
            }
        }
    }

    // 3. afficher les 3 premiers
    printf("Nombre de comptes : %d\n", n);
    printf("Les plus grands soldes :\n");
    for (i = 0; i < n && i < 3; i++) {
        rewind(f);
        rechercherCompte(f, tab[i].idCompte, ligne);

        char *p = strstr(ligne, "solde : ");
        *p = '\0';      // couper la ligne avant "solde"
        printf("%d) %ssolde : %.2f\n", i + 1, ligne, tab[i].solde);
    }

    free(tab);
}



int main() {
    int choix;
    client c;
    compte com;
    int id;
    int idcomptesource , idcomptedestintation;

    do {
        printf("\n========== MENU BANCAIRE ==========\n");
        printf("1. Ajouter un compte bancaire\n");
        printf("2. Afficher les comptes bancaire\n");
        printf("3. Effectuer un depot\n");
        printf("4. Effectuer un retrait\n");
        printf("5. Effectuer un transfert\n");
        printf("6. Rechercher un compte\n");
        printf("7. Verifier le solde\n");
        printf("8. Afficher l'historique des transactions\n");
        printf("9. Afficher les statistiques globales des operations\n");
        printf("0. Quitter\n");

        printf("Votre choix : ");
        scanf("%d", &choix);

        switch (choix) {
            case 1:
                ajouterclient(&c, &com);
                break;

            case 2:
                afficherclient("client.txt");
                break;

            case 3:
                printf("Entrer l'ID du compte pour effectuer le depot : ");
                scanf("%d", &id);
                effectuerundepot(id);
                break;

            case 4:
            printf("Entrer l'ID du compte pour effectuer le retrait : ");
            scanf("%d", &id);
             effectuerunretrait(id);
                break;

            case 5:
            printf("Entrer l'ID du compte qui  va  envoye \n : ");
            scanf("%d", &idcomptesource);
            printf("Entrer l'ID du compte qui  va  recevoire \n : ");
            scanf("%d", &idcomptedestintation);
            effectuertransfert(idcomptesource , idcomptedestintation);
                break;

            case 6:{
            char ligne[200];
            printf("Entrer l'ID du compte : ");
            scanf("%d", &id);
            FILE *f = fopen("client.txt", "r");
            if (f == NULL) {
                printf("Erreur d'ouverture du fichier\n");
                    break;
            }
            if (rechercherCompte(f, id, ligne) == 1) {
                printf("%s\n", ligne);
            } else {
                printf("Compte introuvable\n");
            }
            fclose(f);
            break;
            }




             case 7: {
            char ligne[200];

            printf("Entrer l'ID du compte : ");
            scanf("%d", &id);

            FILE *f = fopen("client.txt", "r");
            if (f == NULL) {
                printf("Erreur d'ouverture du fichier\n");
                break;
            }
            if (rechercherCompte(f, id, ligne) == 1) {
                char *p = strstr(ligne, "solde : ");
                sscanf(p, "solde : %f", &com.solde);
            printf("Le solde du compte %d est : %.2f\n", id, com.solde);
            } else {
                printf("Compte introuvable\n");
            }

            fclose(f);
            break;
            }



            case 8: {
            FILE *f = fopen("transaction.txt", "r");
            if (f == NULL) {
                printf("Aucune transaction\n");
                break;
            }
            afficherHistorique(f);
            fclose(f);
            break;
            }



            case 9: {
            FILE *f = fopen("client.txt", "r");
            if (f == NULL) {
                printf("Aucun client\n");
                break;
            }
            afficherStatistiques(f);
            fclose(f);
            break;
            }


            case 0:
                printf("merci pour votre visite !\n");
                break;

            default:
                printf("Choix invalide !\n");
        }

    } while (choix != 0);

    return 0;
}
