/**
 * @file matrix.h
 * @brief Deklaracja klasy reprezentuj¹cej kwadratow¹ macierz liczb ca³kowitych.
 */

#ifndef MATRIX_H
#define MATRIX_H

#include <iostream>
#include <memory>

 /**
  * @class matrix
  * @brief Reprezentuje kwadratow¹ macierz liczb ca³kowitych.
  *
  * Elementy macierzy s¹ przechowywane w dynamicznie alokowanej tablicy
  * jednowymiarowej w uk³adzie wierszowym.
  */
class matrix {
private:
    std::unique_ptr<int[]> data; ///< Dane macierzy.
    int n; ///< Aktualny wymiar macierzy.
    int allocated_n; ///< Rozmiar zaalokowanego obszaru pamiêci.

public:
    /** @brief Tworzy pust¹ macierz o wymiarze 0 x 0. */
    matrix(void);

    /**
     * @brief Tworzy macierz o podanym wymiarze.
     * @param n Wymiar macierzy.
     */
    matrix(int n);

    /**
     * @brief Tworzy macierz i kopiuje do niej dane.
     * @param n Wymiar macierzy.
     * @param t Tablica zawieraj¹ca elementy macierzy.
     */
    matrix(int n, int* t);

    /**
     * @brief Tworzy kopiê innej macierzy.
     * @param m Macierz Ÿród³owa.
     */
    matrix(const matrix& m);

    /** @brief Niszczy macierz i zwalnia zajmowan¹ pamiêæ. */
    ~matrix(void);

    /**
     * @brief Alokuje pamiêæ i ustawia wymiar macierzy.
     * @param n Nowy wymiar macierzy.
     * @return Referencja do bie¿¹cej macierzy.
     */
    matrix& alokuj(int n);

    /**
     * @brief Wstawia wartoœæ do wybranego elementu macierzy.
     * @param x Indeks wiersza.
     * @param y Indeks kolumny.
     * @param wartosc Wartoœæ elementu.
     * @return Referencja do bie¿¹cej macierzy.
     */
    matrix& wstaw(int x, int y, int wartosc);

    /**
     * @brief Zwraca wartoœæ wybranego elementu.
     * @param x Indeks wiersza.
     * @param y Indeks kolumny.
     * @return Wartoœæ elementu.
     * @throws std::out_of_range Gdy indeks znajduje siê poza macierz¹.
     */
    int pokaz(int x, int y);

    /**
     * @brief Transponuje macierz.
     * @return Referencja do bie¿¹cej macierzy.
     */
    matrix& dowroc(void);

    /**
     * @brief Wype³nia macierz losowymi wartoœciami od 0 do 9.
     * @return Referencja do bie¿¹cej macierzy.
     */
    matrix& losuj(void);

    /**
     * @brief Losowo modyfikuje okreœlon¹ liczbê elementów.
     * @param x Liczba losowanych elementów.
     * @return Referencja do bie¿¹cej macierzy.
     */
    matrix& losuj(int x);

    /**
     * @brief Tworzy macierz diagonaln¹ na podstawie tablicy wartoœci.
     * @param t Tablica wartoœci g³ównej przek¹tnej.
     * @return Referencja do bie¿¹cej macierzy.
     */
    matrix& diagonalna(int* t);

    /**
     * @brief Tworzy macierz z diagonal¹ przesuniêt¹ wzglêdem g³ównej przek¹tnej.
     * @param k Przesuniêcie diagonali.
     * @param t Tablica wartoœci diagonali.
     * @return Referencja do bie¿¹cej macierzy.
     */
    matrix& diagonalna_k(int k, int* t);

    /**
     * @brief Tworzy macierz jednostkow¹.
     * @return Referencja do bie¿¹cej macierzy.
     */
    matrix& przekatna(void);

    /**
     * @brief Wype³nia jedynkami obszar pod g³ówn¹ przek¹tn¹.
     * @return Referencja do bie¿¹cej macierzy.
     */
    matrix& pod_przekatna(void);

    /**
     * @brief Wype³nia jedynkami obszar nad g³ówn¹ przek¹tn¹.
     * @return Referencja do bie¿¹cej macierzy.
     */
    matrix& nad_przekatna(void);

    /**
     * @brief Ustawia wartoœci wskazanej kolumny.
     * @param x Indeks kolumny.
     * @param t Tablica wartoœci.
     * @return Referencja do bie¿¹cej macierzy.
     */
    matrix& kolumna(int x, int* t);

    /**
     * @brief Ustawia wartoœci wskazanego wiersza.
     * @param y Indeks wiersza.
     * @param t Tablica wartoœci.
     * @return Referencja do bie¿¹cej macierzy.
     */
    matrix& wiersz(int y, int* t);

    /**
     * @brief Wype³nia macierz wzorem szachownicy.
     * @return Referencja do bie¿¹cej macierzy.
     */
    matrix& szachownica(void);

    /**
     * @brief Dodaje drug¹ macierz element po elemencie.
     * @param m Macierz dodawana.
     * @return Referencja do bie¿¹cej macierzy.
     * @throws std::invalid_argument Gdy macierze maj¹ ró¿ne wymiary.
     */
    matrix& operator+(matrix& m);

    /**
     * @brief Mno¿y macierze.
     * @param m Macierz bêd¹ca prawym operandem.
     * @return Referencja do bie¿¹cej macierzy.
     * @throws std::invalid_argument Gdy macierze maj¹ ró¿ne wymiary.
     */
    matrix& operator*(matrix& m);

    /** @brief Dodaje wartoœæ do ka¿dego elementu macierzy. */
    matrix& operator+(int a);

    /** @brief Mno¿y ka¿dy element macierzy przez podan¹ wartoœæ. */
    matrix& operator*(int a);

    /** @brief Odejmuje wartoœæ od ka¿dego elementu macierzy. */
    matrix& operator-(int a);

    /** @brief Dodaje wartoœæ do macierzy z lewej strony dzia³ania. */
    friend matrix operator+(int a, matrix& m);

    /** @brief Mno¿y macierz przez wartoœæ z lewej strony dzia³ania. */
    friend matrix operator*(int a, matrix& m);

    /** @brief Odejmuje elementy macierzy od wartoœci. */
    friend matrix operator-(int a, matrix& m);

    /**
     * @brief Wypisuje macierz do strumienia.
     * @param o Strumieñ wyjœciowy.
     * @param m Macierz do wypisania.
     * @return Referencja do strumienia.
     */
    friend std::ostream& operator<<(std::ostream& o, matrix& m);

    /** @brief Zwiêksza ka¿dy element macierzy o jeden. */
    matrix& operator++(int);

    /** @brief Zmniejsza ka¿dy element macierzy o jeden. */
    matrix& operator--(int);

    /** @brief Dodaje wartoœæ do ka¿dego elementu macierzy. */
    matrix& operator+=(int a);

    /** @brief Odejmuje wartoœæ od ka¿dego elementu macierzy. */
    matrix& operator-=(int a);

    /** @brief Mno¿y ka¿dy element macierzy przez wartoœæ. */
    matrix& operator*=(int a);

    /** @brief Ustawia wszystkie elementy macierzy na podan¹ wartoœæ. */
    matrix& operator=(int a);

    /**
     * @brief Dodaje ca³kowit¹ czêœæ liczby do ka¿dego elementu.
     * @param a Liczba, której czêœæ ca³kowita zostanie u¿yta.
     */
    matrix& operator()(double a);

    /**
     * @brief Porównuje macierze element po elemencie.
     * @param m Macierz porównywana.
     * @return `true`, gdy macierze s¹ identyczne.
     */
    bool operator==(const matrix& m);

    /**
     * @brief Sprawdza, czy ka¿dy element jest wiêkszy od odpowiedniego elementu drugiej macierzy.
     */
    bool operator>(const matrix& m);

    /**
     * @brief Sprawdza, czy ka¿dy element jest mniejszy od odpowiedniego elementu drugiej macierzy.
     */
    bool operator<(const matrix& m);

    /**
     * @brief Zwraca wymiar macierzy.
     * @return Liczba wierszy i kolumn macierzy.
     */
    int rozmiar() const { return n; }
};

#endif