#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ===== STRUCTURES =====

typedef struct {
    int id;
    char username[50];
    char password[50];
} Client;

typedef struct {
    int id;
    char nom[50];
    int taille;
    float prix;
} Produit;

typedef struct Panier {
    Produit produit;
    struct Panier* suivant;
} Panier;

Panier* panier = NULL;

// ===== AUTHENTIFICATION =====

// Vérifier login
int login() {
    FILE *f = fopen("clients.txt", "r");
    if (f == NULL) {
        printf("Erreur fichier\n");
        return 0;
    }

    char username[50], password[50];
    Client c;

    printf("Username: ");
    scanf("%s", username);
    printf("Password: ");
    scanf("%s", password);

    while (fscanf(f, "%d,%49[^,],%49[^\n]\n",
                  &c.id, c.username, c.password) != EOF) {

        if (strcmp(username, c.username) == 0 &&
            strcmp(password, c.password) == 0) {

            fclose(f);
            printf("Connexion réussie !\n");
            return 1;
        }
    }

    fclose(f);
    printf("Login incorrect !\n");
    return 0;
}

// Vérifier si username existe
int existeUser(char username[]) {
    FILE *f = fopen("clients.txt", "r");
    if (f == NULL) return 0;

    Client c;

    while (fscanf(f, "%d,%49[^,],%49[^\n]\n",
                  &c.id, c.username, c.password) != EOF) {

        if (strcmp(username, c.username) == 0) {
            fclose(f);
            return 1;
        }
    }

    fclose(f);
    return 0;
}

// Inscription
void registerClient() {
    FILE *f = fopen("clients.txt", "a");
    if (f == NULL) {
        printf("Erreur fichier\n");
        return;
    }

    Client c;

    printf("Nouveau username: ");
    scanf("%s", c.username);

    if (existeUser(c.username)) {
        printf("Username déjà utilisé !\n");
        fclose(f);
        return;
    }

    printf("Mot de passe: ");
    scanf("%s", c.password);

    // générer ID simple
    c.id = rand() % 1000 + 1;

    fprintf(f, "%d,%s,%s\n", c.id, c.username, c.password);

    fclose(f);

    printf("Inscription réussie !\n");
}

// ===== PRODUITS =====

void afficherProduits() {
    FILE *f = fopen("produits.txt", "r");
    Produit p;

    printf("\n--- Produits ---\n");
// [^,] :  “Lire tous les caractères sauf la virgule ,”
    while (fscanf(f, "%d,%49[^,],%d,%f\n",
                  &p.id, p.nom, &p.taille, &p.prix) != EOF) {

        printf("ID:%d | %s | Taille:%d | Prix:%.2f\n",
               p.id, p.nom, p.taille, p.prix);
    }

    fclose(f);
}

Produit chercherProduit(int id) {
    FILE *f = fopen("produits.txt", "r");
    Produit p, vide = {0,"",0,0};

    while (fscanf(f, "%d,%49[^,],%d,%f\n",
                  &p.id, p.nom, &p.taille, &p.prix) != EOF) {

        if (p.id == id) {
            fclose(f);
            return p;
        }
    }

    fclose(f);
    return vide;
}

// ===== PANIER =====

void ajouterPanier() {
    int id;
    printf("ID produit: ");
    scanf("%d", &id);

    Produit p = chercherProduit(id);

    if (p.id == 0) {
        printf("Produit introuvable\n");
        return;
    }

    Panier* n = malloc(sizeof(Panier));
    n->produit = p;
    n->suivant = panier;
    panier = n;

    printf("Ajouté au panier\n");
}

void afficherPanier() {
    Panier* temp = panier;
    float total = 0;

    printf("\n--- Panier ---\n");

    while (temp != NULL) {
        printf("%s | %.2f\n",
               temp->produit.nom,
               temp->produit.prix);

        total += temp->produit.prix;
        temp = temp->suivant;
    }

    printf("Total: %.2f\n", total);
}

// ===== MENU PRINCIPAL =====

void menuApp() {
    int choix;

    do {
        printf("\n===== MENU =====\n");
        printf("1. Voir produits\n");
        printf("2. Ajouter au panier\n");
        printf("3. Voir panier\n");
        printf("0. Logout\n");
        printf("Choix: ");
        scanf("%d", &choix);

        switch (choix) {
            case 1: afficherProduits(); break;
            case 2: ajouterPanier(); break;
            case 3: afficherPanier(); break;
        }

    } while (choix != 0);
}

// ===== MAIN =====

int main() {
    int choix;

    do {
        printf("\n===== ACCUEIL =====\n");
        printf("1. Login\n");
        printf("2. Register\n");
        printf("0. Quitter\n");
        printf("Choix: ");
        scanf("%d", &choix);

        switch (choix) {
            case 1:
                if (login()) {
                    menuApp();
                }
                break;

            case 2:
                registerClient();
                break;
        }

    } while (choix != 0);

    return 0;
}
