/* Participant 1 : Kenfack Guessopn Junior Serges        KENJ22299603
 * Participant 2 : Celestine Djeukam Tchouyomgou         DJEC12328708
 * 
 * Squelette pour classe générique Tableau<T>.
 * Lab3 -- Tableau dynamique générique
 * UQAM / Département d'informatique
 * INF3105 - Structures de données et algorithmes
 * http://ericbeaudry.uqam.ca/INF3105/lab3/
 */

#if !defined(TABLEAU_H_3105)
#define TABLEAU_H_3105

#include <cassert>

template <class T>
class Tableau{

  public:
    Tableau(int capacite_initiale=8);
    Tableau(const Tableau&);
    ~Tableau();

    // Ajouter un element à la fin
    void           ajouter(const T& element);

    // Vider le tableau
    void           vider() ;

    // Retourne le nombre d'éléments dans le tableau
    int            taille() const;

    // Insère element à position index. Les éléments à partir de index sont décalés d'une position.
    void           inserer(const T& element, int index=0) ;

    // Enlève l'element à position index. Les éléments après index sont décalés d'une position.
    void           enlever(int index=0) ;
        
    // Cherche et retourne la position de l'élément. Si non trouvé, retourne -1.
    int            chercher(const T& element) const ;

    // Retourne l'element a la position index : getter
    const T&       operator[] (int index) const ;

    // Retourne l'element a la position index : setter (elements.ajouter(index) par exemple)
    T&             operator[] (int index);

    // Retourne true si les deux tableaux sont identiques
    bool           operator == (const Tableau<T>& autre) const ;

    // Constructeur de copie
    Tableau<T>&    operator = (const Tableau<T>& autre) ;

    // Enlève le dernier élément du tableau
    void           enlever_dernier();

    // Retourne true si l'élément est dans le tableau
    bool           contient(const T& element) const;

    // Fonctions utilitaires
    bool           vide() const {return nbElements==0;}

    // Retourne une copie du tableau, mais sans doublons.
    Tableau<T> sans_doublons(bool garderPremier=true) const;
    // Supprime les doublons du tableau et retourne le nombre d'occurrences supprimées.
    int supprimer_doublons(bool garderPremier=true);

  private:
    T*             elements;
    int            nbElements;
    int            capacite;
};


// ---------- Définitions, modèles de -------------
// En C++, les définitions sont habituellement dans des fichiers sources .cpp.
// Les classes "template" sont souvent une exception à cette règle.
// Ces modèles devant être instanciés, on les mets dans un fichier .h.

template <class T>
Tableau<T>::Tableau(int capacite_)
{
    Tableau::elements = new T[capacite_]; // On crée un tableau dynamique avec cette capacité
    Tableau::nbElements = 0; // Au début, aucun élément dans le tableau
    Tableau::capacite = capacite_; // On retient la capacité actuelle
}

template <class T>
Tableau<T>::Tableau(const Tableau& autre)
{
    capacite = autre.capacite; // On copie la capacite
    nbElements = autre.nbElements; // On copie la taille
    elements = new T[capacite]; // On alloue un nouveau tableau
    
    // Copier tous les elements un par un
    for (int i = 0; i < nbElements; i++) {
        elements[i] = autre.elements[i]; // On recopi chaque valeur
    }
}

template <class T>
Tableau<T>::~Tableau()
{
    delete[] elements; // On libere la memoire
}

template <class T>
int Tableau<T>::taille() const
{
    return nbElements; // On renvoie le nombre d'element
}

template <class T>
void Tableau<T>::ajouter(const T& item)
{
    if (nbElements >= capacite) { // Si notre tableau est plein, On double la capacité
        T* newElements = new T[capacite * 2]; 
        for (int i = 0; i < nbElements; i++){
            newElements[i] = elements[i]; // On copie les anciens éléments dans le nouveau tableau
        }
        delete[] elements; // On libere l'ancien tableau
        elements = newElements; // On utilise le nouveau tableau
        capacite = capacite * 2; // On met à jour la capacité
    }
    elements[nbElements] = item; // On ajoute l'élément à la fin
    nbElements = nbElements + 1; // La taille augmente de 1
}

template <class T>
void Tableau<T>::inserer(const T& element, int index)
{
    assert(index >= 0 && index <= nbElements); 
    if (nbElements >= capacite) { // Si le tableau est plein, on agrandit en doublant la capacite
        T* newElements = new T[capacite * 2];
        for (int i = 0; i < nbElements; i++){
            newElements[i] = elements[i]; // On copie les anciens éléments
        }
        delete[] elements; //On libere l'encien tableau
        elements = newElements; // On renomme la variable
        capacite = capacite * 2; // On met à jour la capacité
    }
    for (int i = nbElements - 1; i >= index; i--){
        elements[i+1] = elements[i]; // On décale a droite pour faire de la place
    }
    elements[index] = element; // On insere l'élément à la position index
    nbElements = nbElements + 1; // La taille augmente de 1
}

template <class T>
void Tableau<T>::enlever(int index)
{
    assert(index >= 0 && index < nbElements);
    for (int i = index; i < nbElements - 1; i++){
        elements[i] = elements[i+1]; // On décale à gauche pour combler le trou
    }
    nbElements = nbElements - 1; // La taille diminue
}

template <class T>
int Tableau<T>::chercher(const T& element) const
{
    for (int i = 0; i < nbElements; i++){
        if (elements[i] == element) { // On compare chaque élément
            return i; // On retourne la position trouvée
        }
    }
    return -1; // Pas trouvé
}

template <class T>
void Tableau<T>::vider()
{
    nbElements = 0; 
}

template <class T>
const T& Tableau<T>::operator[] (int index) const
{
    assert(index >= 0 && index < nbElements); // On vérifie que l'index existe
    return elements[index]; // On retourne l'element a la position index
}

template <class T>
T& Tableau<T>::operator[] (int index)
{
    assert(index >= 0 && index < nbElements); // On vérifie l'index
    return elements[index]; // On retourne l'element a la position index
}

template <class T>
Tableau<T>& Tableau<T>::operator = (const Tableau<T>& autre)
{
    if (this != &autre) {
        delete[] elements; // On libere nos anciens éléments
        elements = new T[autre.capacite]; // On alloue la bonne capacité
        for (int i = 0; i < autre.nbElements; i++) {
            elements[i] = autre.elements[i]; // On copie les valeurs
        }
        this->nbElements = autre.nbElements; // On copie la taille
        this->capacite = autre.capacite; // On copie la capacité
    }
    return *this; // On retourne la référence sur nous-même
}

template <class T>
bool Tableau<T>::operator == (const Tableau<T>& autre) const
{
    if (nbElements != autre.nbElements) { // Tailles différentes => pas égaux
        return false;
    }
    for (int i = 0; i < nbElements; i++) {
        if (elements[i] != autre.elements[i]) { // Un élément diffère alors pas egaux
            return false;
        }
    }
    return true; // Tous identiques alors egaux
}

template <class T>
void Tableau<T>::enlever_dernier()
{
    assert(nbElements > 0); // le tableau doit avoir au moins un élément
    nbElements = nbElements - 1; // On enlève le dernier élément
}

template <class T>
bool Tableau<T>::contient(const T& element) const
{
    for (int i = 0; i < nbElements; i++) {
        if (elements[i] == element) { // Si on trouve l'élément
            return true; // On dit oui
        }
    }
    return false; // Sinon non
}

template <class T>
Tableau<T> Tableau<T>::sans_doublons(bool garderPremier) const {
    int n = nbElements; // Nombre d'éléments actuel
    if (n <= 1) return *this; // C'est deja sans doublons si 0 ou 1 élément
    // On cree un tableau d'indices et on le rempli
    Tableau<int> indices; // On va trier des indices, pas les valeurs directement
    for (int i = 0; i < n; i++) indices.ajouter(i); 

    // Tri par insertion des indices selon la valeur des elements
    for (int i = 1; i < n; i++) {
        int j = i;
        while (j > 0 && elements[indices[j-1]] > elements[indices[j]]) { // Place l'indice au bon endroit
            int valeur = indices[j];
            indices[j] = indices[j-1];
            indices[j-1] = valeur;
            j--;
        }
    }
    // Marquer les doublons sur les indices tries
    char* aGarder = new char[n]; // 1 = garder, 0 = supprimer
    for (int i = 0; i < n; i++) aGarder[i] = 1; // Par défaut, on garde tout

    if (garderPremier) {
        for (int i = 1; i < n; i++) {
            if (elements[indices[i]] == elements[indices[i-1]]) { // Doublon trouvé, On enlève les suivants
                aGarder[indices[i]] = 0; 
            }
        }
    } else {
        for (int i = n-1; i > 0; i--) {
            if (elements[indices[i]] == elements[indices[i-1]]) { // Doublon trouvé, On enlève les premiers
                aGarder[indices[i-1]] = 0;
            }
        }
    }
    // Construction du résultat
    Tableau<T> resultat; // Nouveau tableau sans doublons
    for (int i = 0; i < n; i++) {
        if (aGarder[i]) { // On garde seulement les elements marqués de 1
            resultat.ajouter(elements[i]); // On ajoute dans le résultat
        }
    }
    delete[] aGarder; // On libère le tableau temporaire
    return resultat; // On retourne la copie sans doublons
}

template <class T>
int Tableau<T>::supprimer_doublons(bool garderPremier) {
    int nombreElements = nbElements; // On retient la taille initiale du tableau
    if (nombreElements <= 1) return 0; // Rien à supprimer si 0 ou 1 elements seulement dans le tableau

    // créer un tableau d'indices et le remplir
    Tableau<int> indices; // on trie des indices pour repérer les doublons
    for (int i = 0; i < nombreElements; i++) indices.ajouter(i); 
    
    // Tri par insertion des indices
    for (int i = 1; i < nombreElements; i++) {
        int j = i;
        while (j > 0 && elements[indices[j-1]] > elements[indices[j]]) { // Place l'indice correctement
            int valeur = indices[j];
            indices[j] = indices[j-1];
            indices[j-1] = valeur;
            j--;
        }
    }

    // Marquer les doublons
    char* aGarder = new char[nombreElements]; // a 1 on garde, a 0 on supprime
    for (int i = 0; i < nombreElements; i++) aGarder[i] = 1; // On garde tout au départ

    if (garderPremier) {
        for (int i = 1; i < nombreElements; i++) {
            if (elements[indices[i]] == elements[indices[i-1]]) { // Doublon trouvé, On enlève les suivants
                aGarder[indices[i]] = 0; 
            }
        }
    } else {
        for (int i = nombreElements-1; i > 0; i--) {
            if (elements[indices[i]] == elements[indices[i-1]]) { // Doublon trouvé, On enleve les premiers
                aGarder[indices[i-1]] = 0;
            }
        }
    }

    int index = 0; // Prochaine position ou écrire
    for (int i = 0; i < nombreElements; i++) {
        if (aGarder[i]) { // On garde cet élément
            if (index != i) elements[index] = elements[i]; // On déplace si besoin
            index++; // On avance la taille utile
        }
    }
    nbElements = index; // On met à jour la taille

    delete[] aGarder; // On libère le tableau temporaire
    return nombreElements - nbElements; // On retourne combien ont été supprimés
}
   

#endif //define TABLEAU_H_3105
