/* Petit programme pour tester manuellement la fonction Tableau<T>::sans_doublons().
   La fonction supprimer_doublons n'est pas utilisée.
   Vous pouvez adapter ce programme pour
   g++ -o tp1 tp1.cpp
   ./tp1 [P|D] [nomfichier] 
*/

#include <iostream>
#include <fstream>
#include "tableau.h"

// Le flux is est référence sur un flux de lecteur de fichier OU sur std::cin.
int tp1(std::istream& is, bool premier=true){
    // Lire les nombres
    Tableau<int> tab;
    is >> std::ws;
    while(is && !is.eof()){ // Sort à la fin du fichier (eof). Si cin, tapez [Ctrl]+[D]
        int entier;
        is >> entier >> std::ws; //>>ws force la lecture des caractères espaces blancs (' ', '\t', '\n', ...).
        tab.ajouter(entier);
    }
    
    // Appel de la fonction
    Tableau<int> tabsansdoublons = tab.sans_doublons(premier);

    // Affichage du résultat
    for(int i=0;i<tabsansdoublons.taille();i++){
        if(i>0)
            std::cout << '\t';
        std::cout << tabsansdoublons[i];
    }
    std::cout << std::endl;
    return 0;
}

/* Point d'entrée en C++.
 Exemple:  ./tp1 P tests/test0.txt
  argv[0]="./tp1"
  argv[1]="P"
  argv[2]="tests/test0.txt"        */
int main(int argc, const char** argv){
    bool garder_premier=true;
    if(argc>1){
        switch(argv[1][0]){
            case 'P':
            case 'p':
                garder_premier=true;
                break;
            case 'D':
            case 'd':
                garder_premier=false;
                break;
            default:
                std::cout << "Erreur premier paramètre !" << std::endl;
                return 1;
        }
    }
    if(argc>2){
        std::ifstream ifichier(argv[2]);
        return tp1(ifichier, garder_premier);
    }else{
        return tp1(std::cin, garder_premier);
    }
}
