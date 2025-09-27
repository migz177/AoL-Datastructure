#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>


// Penjelasan code ada di word 

struct data {
    char ID[10];
    char brand[30];
    char category[21];
    int key;
    int price;
    int stock;

    int height;
    data *left;
    data *right;
}*root = NULL;

bool deleteFound = false;
bool updateSucc = false;

data *createNewNode (const char *ID, const char *brand, const char *category, int price, int stock, int key){
    data *newNode = (struct data*) malloc (sizeof(data));
    strcpy (newNode->ID, ID);
    strcpy (newNode->brand, brand);
    strcpy (newNode->category, category);
    newNode->price = price;
    newNode->stock = stock;
    newNode->key = key;

    newNode->height = 1;
    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}

int getKey (const char *treatment){
    int total = 0;
    for (int i = 0; i < strlen (treatment); i++){
        total += treatment[i];
    }

    return total;
}

int getHeight (data *curr){
    if (curr == NULL) return 0;

    return curr->height;
}

int max (int left, int right){
    if (left < right) return right;
    return left;
}

int setHeight (data *curr){
    int heightLeft = getHeight (curr->left);
    int heightRight = getHeight (curr->right);
    int dataHeight = max(heightLeft, heightRight) + 1;
    return dataHeight;
}

int bFactor (data *curr){
    int heightLeft = getHeight (curr->left);
    int heightRight = getHeight (curr->right);
    int balanceFactor = heightLeft - heightRight;

    return balanceFactor;
}

data *leftRotate (data *curr){
    data *y = curr->right;
    data *z = y->left;

    curr->right = z;
    y->left = curr;

    curr->height = setHeight (curr);
    y->height = setHeight (y);

    return y;
}

data *rightRotate (data *curr){
    data *y = curr->left;
    data *z = y->right;

    curr->left = z;
    y->right = curr;

    curr->height = setHeight (curr);
    y->height = setHeight (y);

    return y;
}

data *insert (data *curr, const char* ID, const char *brand, const char *category, int price, int stock, int key){
    if (curr == NULL) return createNewNode (ID, brand, category, price, stock, key);
    if (key < curr->key) { 
        curr->left = insert (curr->left, ID, brand, category, price, stock, key);
    }
    else if (key > curr->key){
        curr->right = insert (curr->right, ID, brand, category, price, stock, key);
    }
    else return curr;

    curr->height = setHeight (curr);
    int balanceFactor = bFactor (curr);

    if (balanceFactor > 1){
        if (key < curr->left->key){ 
            return rightRotate (curr);
        }
        else if (key > curr->left->key){
            curr->left = leftRotate (curr->left);
            return rightRotate (curr);
        }
    }
    else if (balanceFactor < -1){
        if (key > curr->right->key){
            return leftRotate (curr);
        }
        else if (key < curr->right->key){
            curr->right = rightRotate (curr->right);
            return leftRotate (curr);
        }
    }

    return curr;
}

data *deleteNode (data *curr, int delkey){
     if (curr == NULL) return NULL;
    if (delkey < curr->key) {
        curr->left = deleteNode (curr->left, delkey);
    }
    else if (delkey > curr->key){
        curr->right = deleteNode (curr->right, delkey);
    }
    else {
        deleteFound = true;
        if (curr->right == NULL && curr->left == NULL){
            free(curr);
            return NULL;
        }
        if (curr->right == NULL){
            data *temp = curr->left;
            free (curr);
            return temp;
        }
        else if (curr->left == NULL){
            data *temp = curr->right;
            free (curr);
            return temp;
        }
        
        data *is = curr->right;
        while (is->left != NULL){
            is = is->left;
        }

        strcpy (curr->ID, is->ID);
        strcpy (curr->brand, is->brand);
        strcpy (curr->category, is->category);
        curr->stock = is->stock;
        curr->price = is->price;
        curr->key = is->key;

        curr->right = deleteNode (curr->right, is->key);
    }

    curr->height = setHeight (curr);
    int balanceFactor = bFactor(curr);

    if (balanceFactor > 1){
        if (bFactor (curr->left) >= 0){
            return rightRotate (curr);
        }
        else if (bFactor (curr->left) < 0){
            curr->left = leftRotate (curr->left);
            return rightRotate (curr);
        }
    }
    else if (balanceFactor < -1){
        if (bFactor (curr->right) <= 0){
            return leftRotate (curr);
        }
        else if (bFactor (curr->right) > 0){
            curr->right = rightRotate (curr->right);
            return leftRotate (curr);
        }
    }
    return curr;
}

int searchID(data *curr, int searchKey){
    if(curr == NULL){
        return 0;
    }
    if (searchKey == curr->key){
        return 1;
    }
    if(searchKey < curr->key){
        return searchID(curr->left, searchKey);
    }
    else { 
        return searchID(curr->right, searchKey);
    }
}

void update (data *curr, int key, int newStock){
    if (curr == NULL){
        printf ("Data not found!\n");
        return;
    }
    if (key < curr->key) update (curr->left, key, newStock);
    else if (key > curr->key) update (curr->right, key, newStock);
    else {
        updateSucc = true;
        curr->stock = newStock;
    }
}

void header (){
    printf ("ID\t\t | Brand\t\t\t| Category\t\t\t |Price\t\t\t |Stock\n");
}

int checkBrand (data *curr, const char *brand){
    int flag = 0;
    if (curr != NULL) {
        flag = checkBrand(curr->left, brand);
        if (strcmp(curr->brand, brand) == 0) {
            flag = 1;
            return flag;
        }
        if (!flag) { 
            flag = checkBrand(curr->right, brand);
        }
    }
    return flag; 
}

void viewBrand (data *curr, const char *brand){
    if (curr != NULL) {
        viewBrand(curr->left, brand);
        if (strcmp(curr->brand, brand) == 0) {
            printf("%s\t\t | %s\t\t\t| %s\t\t\t |%d\t\t\t |%d\n ", curr->ID, curr->brand, curr->category, curr->price, curr->stock);
        }
        viewBrand(curr->right, brand);
    }
}

void inorder (data *curr){
    if(curr != NULL){
		inorder(curr->left);
        printf("%s\t\t | %s\t\t\t| %s\t\t\t |%d\t\t\t |%d\n ", curr->ID, curr->brand, curr->category, curr->price, curr->stock);
		inorder(curr->right);
	}
}

void preorder (data *curr){
    if(curr != NULL){
        printf("%s\t\t | %s\t\t\t| %s\t\t\t |%d\t\t\t |%d\n ", curr->ID, curr->brand, curr->category, curr->price, curr->stock);
		preorder(curr->left);
		preorder(curr->right);
	}
}

void postorder (data *curr){
    if(curr != NULL){
		postorder(curr->left);
		postorder(curr->right);
        printf("%s\t\t | %s\t\t\t| %s\t\t\t |%d\t\t\t |%d\n ", curr->ID, curr->brand, curr->category, curr->price, curr->stock);
	}
}


int main (){
    root = insert (root, "ADI050", "Adidas", "Jacket", 5000, 12, 355);
    root = insert (root, "NIK070", "Nike", "Vest", 7482, 7, 377);
    root = insert (root, "ADI100", "Adidas", "Cardigan", 5000, 12, 351);
    root = insert (root, "SIG283", "Signore", "Sweater", 5000, 12, 384);
    root = insert (root, "ADI853", "Adidas", "Jacket", 5000, 12, 366);
    root = insert (root, "POL100", "POLO", "Cardigan", 5000, 12, 380);
    root = insert (root, "UNI100", "Uniqlo", "Jacket", 5000, 12, 381);
    root = insert (root, "RAL222", "Ralph Lauren", "Sweater", 5000, 12, 373);
    root = insert (root, "BOG999", "Boggeta", "Cardigan", 5000, 12, 387);
    root = insert (root, "GIO002", "Giordano", "Vest", 5000, 12, 369);
    int option; 
    do {
        printf ("Welcome to Group8 Collections\n");
        printf ("1. View Collection\n");
        printf ("2. Insert Collection\n");
        printf ("3. Delete Collection\n");
        printf ("4. Update Collection\n");
        printf ("5. Search Collection\n");
        printf ("0. Exit\n");
        printf (">>");
        scanf ("%d", &option); getchar ();
        switch (option){
            case 1 : {
                if (root == NULL) {
                    printf ("no data\n");
                } 
                int inputview;
                do {
                    printf ("1. View All Data\n");
                    printf ("2. View Certain Data\n");
                    printf (">> ");
                    scanf ("%d", &inputview); getchar ();
                }while (inputview < 1 || inputview > 2);
                if (inputview == 2){
                    char jawabCertain[101];
                    printf ("Input Brand that you want to see : ");
                    scanf ("%[^\n]", jawabCertain); getchar ();
                    int checker = checkBrand (root, jawabCertain);
                    if (checker == 1){
                        header ();
                        viewBrand (root, jawabCertain);
                    }
                    else printf ("Data not found!\n");
                }
                else if (inputview == 1){
                    char jawab[10];
                    do {
                        printf ("input view order[preorder | inorder | postorder]: "); 
                        scanf ("%s", jawab); getchar ();
                        if (strcmp (jawab, "preorder") == 0){
                            header ();
                            preorder (root);
                        }
                        else if (strcmp (jawab, "postorder") == 0){
                            header ();
                            postorder (root);
                        }
                        else if (strcmp (jawab, "inorder") == 0){
                            header ();
                            inorder (root);
                        }
                    }while (!(strcmp (jawab, "preorder") == 0 || strcmp (jawab, "postorder") == 0 || strcmp (jawab, "inorder") == 0));
                }
                break;
            }
            case 2 : {
                printf ("Insert New Clothing Brand\n");
                char brand[30];
                do {    
                    printf ("Insert new brand name[3-20] (inclusive): ");
                    scanf ("%[^\n]", brand); getchar();
                }while ((strlen(brand) < 3 || strlen (brand) > 20));
                char category[21];
                do {
                    printf ("Insert the category of the brand [Jacket | Sweater | Cardigan | Hoodie | Vest ]: ");
                    scanf ("%[^\n]", category); getchar ();
                }while (!(strcmp (category, "Jacket") == 0 || strcmp (category, "Sweater") == 0 || strcmp (category, "Cardigan") == 0 || strcmp (category, "Hoodie") == 0 || strcmp (category, "Vest") == 0));
                int price;
                do {
                    printf ("Input %s price[5000...1000000] : ", brand);
                    scanf ("%d", &price); getchar ();
                }while (price < 5000 || price > 1000000);
                int stock;
                do {
                    printf ("Input %s stock [>0] : ", brand);
                    scanf ("%d", &stock); getchar ();
                }while (stock <= 0);
                char ID[10];
                int random = rand () % 1000;
                sprintf (ID, "%c%c%c%d", toupper(brand[0]), toupper(brand[1]), toupper (brand[2]), random);
                int key = getKey (ID);
                root = insert (root, ID, brand, category, price, stock, key);
                printf ("\n\n");
                printf ("[New Brand is successfully inserted]\n");
                printf ("Press enter to continue...\n");
                getchar ();
                break;
            }
            case 3 : {
                char deleteID[101];
                if (root == NULL) printf ("no data\n");
                else {
                    printf ("DELETE BRAND\n");
                    printf ("================\n");
                    printf ("input ID to be deleted: ");
                    scanf ("%[^\n]", deleteID); getchar ();
                    int key = getKey (deleteID);
                    root = deleteNode (root, key);
                    if (deleteFound) {
                        deleteFound = false;
                        printf ("[Delete successfully]\n");
                        printf ("Press enter to continue...\n");
                        getchar ();
                    }
                    else {
                        printf ("Data not found\n");
                        printf ("Press enter to continue...\n");
                        getchar ();
                    }
                }
                break;
            }
            case 4 : {
                char updateID[21];
                int newStock;
                if (root == NULL) printf ("no data\n");
                else {
                    printf ("Update Stock\n");
                    printf ("================\n");
                    printf ("Input ID to update the stock: ");
                    scanf ("%[^\n]", updateID); getchar ();
                    printf ("Input stock : ");
                    scanf ("%d", &newStock); getchar ();
                    int key = getKey (updateID);
                    update (root, key, newStock);
                    if (updateSucc) {
                        updateSucc = false;
                        printf ("[Updated]\n");
                    }
                    printf ("Press enter to continue...\n");
                    getchar ();
                }
                break;
            }
            case 5 : {
                char search[21];
                printf ("Input ID to search : ");
                scanf ("%s", search); getchar ();
                int asciiSearch = getKey (search);
                int check = searchID (root, asciiSearch);
                if (check == 1){
                    printf ("Data found\n");
                }
                else printf ("Data not found\n");
                break;
            }
        }
    }while (option != 0);
}