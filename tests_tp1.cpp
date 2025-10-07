/*  TP1 -- Tableau dynamique générique
 *  INF3105 | Structures de données et algorithmes
 *  UQAM | Département d'informatique
 *  http://ericbeaudry.uqam.ca/INF3105/tp1/
 *
 *  Le programme tests_tp1.cpp contient quelques tests pour les 2 fonctions spécifiques du TP1.
 */
 
#include "tableau.h"
#include <iostream>

bool test_sans_doublons(int* nombres, int nn, int* resultatattendu, int nr, bool garder_premier){
    Tableau<int> t;
    for(int i=0;i<nn;i++)
        t.ajouter(nombres[i]);

    Tableau<int> tsd = t.sans_doublons(garder_premier);

    if(tsd.taille() != nr){
        std::cout << "Erreur Taille!" << std::endl;
        return false; 
    }

    for(int i=0;i<nr;i++)
        if(tsd[i]!=resultatattendu[i]){
            std::cout << "Erreur i=" << i << std::endl;
            return false;
        }

    return true;
}

bool test1(){
    std::cout << "test1()" << std::endl;
    int nombres[] = {1, 5, 7, 5, 9, 1, 7, 7};
    int nn = sizeof(nombres)/sizeof(int);
    int rattendu[] = {1, 5, 7, 9};
    int nr = sizeof(rattendu)/sizeof(int);
    return test_sans_doublons(nombres, nn, rattendu, nr, true);
}

bool test2(){
    std::cout << "test2()" << std::endl;
    int nombres[] = {1, 5, 7, 5, 9, 1, 7, 7};
    int nn = sizeof(nombres)/sizeof(int);
    int rattendu[] = {5, 9, 1, 7};
    int nr = sizeof(rattendu)/sizeof(int);
    return test_sans_doublons(nombres, nn, rattendu, nr, false);
}

bool test_supprimer_doublons(int* nombres, int nn, int* resultatattendu, int nr, bool garder_premier){
    Tableau<int> t;
    for(int i=0;i<nn;i++)
        t.ajouter(nombres[i]);

    t.supprimer_doublons(garder_premier);

    if(t.taille() != nr){
        std::cout << "Erreur Taille!" << std::endl;
        return false; 
    }

    for(int i=0;i<nr;i++)
        if(t[i]!=resultatattendu[i]){
            std::cout << "Erreur i=" << i << " : t[i]=" << t[i] << " resultatattendu[i]=" << resultatattendu[i] << std::endl;
            return false;
        }

    return true;
}

bool test3(){
    std::cout << "test3()" << std::endl;
    int nombres[] = {1, 5, 7, 5, 9, 1, 7, 7};
    int nn = sizeof(nombres)/sizeof(int);
    int rattendu[] = {1, 5, 7, 9};
    int nr = sizeof(rattendu)/sizeof(int);
    return test_supprimer_doublons(nombres, nn, rattendu, nr, true);
}

bool test4(){
    std::cout << "test4()" << std::endl;
    int nombres[] = {1, 5, 7, 5, 9, 1, 7, 7};
    int nn = sizeof(nombres)/sizeof(int);
    int rattendu[] = {5, 9, 1, 7};
    int nr = sizeof(rattendu)/sizeof(int);
    return test_supprimer_doublons(nombres, nn, rattendu, nr, false);
}

// Les fonctions test5() à test8() utilisent la class A pour compter le nombre
// d'opérations effectuées (construction, desctruction, affectation et comparaison).
// Dans le présent contexte, la classe A contient uniquement un entier x.
// Elle permet de créer le type Tableau<A>.

long compteurOperationsA = 0;
class A{
  private:
    int x;
  public:
    A(int x_=0) : x(x_) { compteurOperationsA++; }
    A(const A& o) : x(o.x) { compteurOperationsA++; }
    ~A(){compteurOperationsA++;}
    
    bool operator < (const A& o) const{ 
       compteurOperationsA++;
       return x < o.x;
    }
    bool operator <= (const A& o) const{ 
       compteurOperationsA++;
       return x <= o.x;
    }
    bool operator == (const A& o) const{ 
       compteurOperationsA++;
       return x == o.x;
    }
    bool operator >= (const A& o) const{ 
       compteurOperationsA++;
       return x >= o.x;
    }
    bool operator > (const A& o) const{ 
       compteurOperationsA++;
       return x > o.x;
    }
    A& operator=(const A& o) {
        x = o.x;
        compteurOperationsA++;
        return *this;
    }
};

void test5(){
    compteurOperationsA = 0;
    Tableau<A> t;
    for(int i=0;i<100;i++)
        t.ajouter(A(i));
    for(int i=2;i<100;i+=10)
        t.ajouter(A(i));
    Tableau<A> tsd = t.sans_doublons(true);
    std::cout << "test5() : " << compteurOperationsA << std::endl;
}

void test6(){
    compteurOperationsA = 0;
    Tableau<A> t;
    for(int i=0;i<100;i++)
        t.ajouter(A(i));
    for(int i=2;i<100;i+=5)
        t.ajouter(A(i));
    t.supprimer_doublons(true);
    std::cout << "test6() : " << compteurOperationsA << std::endl;
}

void test7(){
    compteurOperationsA = 0;
    Tableau<A> t;
    for(int i=0;i<100;i++)
        t.ajouter(A(i));
    for(int i=2;i<100;i+=10)
        t.ajouter(A(i));
    Tableau<A> tsd = t.sans_doublons(false);
    std::cout << "test7() : " << compteurOperationsA << std::endl;
}

void test8(){
    compteurOperationsA = 0;
    Tableau<A> t;
    for(int i=0;i<100;i++)
        t.ajouter(A(i));
    for(int i=2;i<100;i+=5)
        t.ajouter(A(i));
    t.supprimer_doublons(false);
    std::cout << "test8() : " << compteurOperationsA << std::endl;
}

void test10(){
    compteurOperationsA = 0;
    Tableau<A> t;
    for(int i=0;i<2000;i++)
        t.ajouter(A(i));
    for(int i=2;i<2000;i+=5)
        t.ajouter(A(i));
    t.supprimer_doublons(true);
    t.supprimer_doublons(false);
    t.sans_doublons(true);
    t.sans_doublons(false);
    std::cout << "test10() : " << compteurOperationsA << std::endl;
}


int main(){
    int nbtestsOK = test1()
     + test2()
     + test3()
     + test4();
    std::cout << std::endl << "-----" << std::endl; 
    std::cout << "nbtestsOK=" << nbtestsOK << std::endl;
    std::cout << std::endl << "-----" << std::endl; 
    test5();
    test6();
    test7();
    test8();
    test10();
    return nbtestsOK;
}
