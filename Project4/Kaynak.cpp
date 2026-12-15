#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 50

struct nodetype {
    char ad[MAX];
    char tel[MAX];
    struct nodetype* left;
    struct nodetype* right;
};

typedef struct nodetype* NODEPTR;

NODEPTR getnode(void) {
    NODEPTR p = (NODEPTR)malloc(sizeof(struct nodetype));
    return p;
}

NODEPTR Yarat(char* ad, char* tel) {
    NODEPTR p = getnode();
    strcpy(p->ad, ad);
    strcpy(p->tel, tel);
    p->left = NULL;
    p->right = NULL;
    return p;
}

int BSTgiris(NODEPTR* agac, char* ad, char* tel) {
    NODEPTR p = *agac;
    NODEPTR q = NULL;

    while (p != NULL) {
        if (strcmp(ad, p->ad) == 0)
            return 1;

        q = p;
        if (strcmp(ad, p->ad) < 0)
            p = p->left;
        else
            p = p->right;
    }

    NODEPTR v = Yarat(ad, tel);

    if (q == NULL)
        *agac = v;
    else if (strcmp(ad, q->ad) < 0)
        q->left = v;
    else
        q->right = v;

    return 2;
}

NODEPTR ara(NODEPTR root, char* ad) {
    while (root != NULL) {
        if (strcmp(ad, root->ad) == 0)
            return root;
        else if (strcmp(ad, root->ad) < 0)
            root = root->left;
        else
            root = root->right;
    }
    return NULL;
}

void inorder(NODEPTR root) {
    if (root != NULL) {
        inorder(root->left);
        printf("Ad: %s  Tel: %s\n", root->ad, root->tel);
        inorder(root->right);
    }
}

void reverseInorder(NODEPTR root) {
    if (root != NULL) {
        reverseInorder(root->right);
        printf("Ad: %s  Tel: %s\n", root->ad, root->tel);
        reverseInorder(root->left);
    }
}

int main() {
    NODEPTR agac = NULL;
    int secim;
    char ad[MAX], tel[MAX];
    NODEPTR sonuc;

    do {
        printf("Rehber \n");
        printf("1. Yeni arkadas ekle\n");
        printf("2. Telefon numarasi ara\n");
        printf("3. Tum arkadaslari listele (A-Z)\n");
        printf("4. Tum arkadaslari listele (Z-A)\n");
        printf("0. Cikis\n");
        printf("Seciminiz: ");
        scanf("%d", &secim);

        getchar();

        switch (secim) {
        case 1:
            printf("Ad: ");
            scanf(" %49[^\n]", ad);
            printf("Telefon: ");
            scanf(" %49[^\n]", tel);

            if (BSTgiris(&agac, ad, tel) == 1)
                printf("Bu isim zaten kayitli!\n");
            else
                printf("Kayit eklendi.\n");
            break;

        case 2:
            printf("Aranacak ad: ");
            scanf(" %49[^\n]", ad);
            sonuc = ara(agac, ad);

            if (sonuc != NULL)
                printf("Telefon numarasi: %s\n", sonuc->tel);
            else
                printf("Kayit bulunamadi.\n");
            break;

        case 3:
            printf("\nA-Z Sirali Liste\n");
            inorder(agac);
            break;

        case 4:
            printf("\nZ-A Sirali Liste\n");
            reverseInorder(agac);
            break;

        case 0:
            printf("Programdan cikiliyor...\n");
            break;

        default:
            printf("Gecerli bir secim giriniz!\n");
        }

    } while (secim != 0);

    return 0;
}
