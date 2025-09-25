# Image-processing
Avem 2 fisiere: imageprocessing.c si interactive.c

in imageprocessing.c:

1) am luat matricea si am intors o conform cerintei cu ajutorul
unui auxiliar
2) am alocat dinamic o matrice pe invers si i am dat valorile intoarse la stanga din
imagine, dupa am dat free la imagine, deoarece returnez matricea alocata
3) am alocat dinamic o matrice pe care am lucrat conform parametrilor dati si am returnat o,
urmand sa dau free la imagine
4) am alocat dinamic o matrice, i am dat valorile cerute pe fiecare pixel de culoare,
i am adaugat randurile si coloanele si am dat free la imagine
5) am alocar dinamic o matrice, am copiat imaginea dst in ea, am efectuat lipirea pe copie
si am dat free imaginii dst
6) am luat parametrii pentru centrul filtrului, coordonatele pe care vreau sa lucrez,
un auxiliar si suma, am alocat dinamic o matrice pe care am aplicaat filtrul corespunzator
cerintei, adaugand suma termenilor ceruti creati de filtru, testand cu auxiliarul ca se 
respecta valoarea de culoare a pixelului si am dat free imaginii

in interactive.c:
am luat variabilele de care am avut nevoie si am creat 2 structuri pentru imaginile citite
si pentru filtrele citite, structuri in care o sa le pun. am pornit un do while in care citesct
sirul cerut si cu ajutorul functiei strcmp compar cu cazurile cerute si intru in functiile cautate.
a) pentru load, am alocat dinamic o matrice, am apelat functia din bmp si am introdus o in structura
b) pentru save, am citit indexul matricei pe care vreau sa o salvez, path ul, si am apelat functia
din bmp
c) pentru "ah", am citit indexul matricei si am apelat functia specifica in structura
d) pentru "ar", am alocat dinamic o matrice in care am apelat functia specifica si am introdus o
in structura
e) pentru "ac", am citit variabilele cerute si am introdus functia specifica in structura
f) pentru "ae", am citit variabilele cerute si am introdus functia specifica in structura
g) pentru "ap", am citit variabilele cerute si am introdus functia specifica in structura
h) pentru "cf", am declarat dinamic o matrice pe care am introdus valorile citite ca sa creez
filtrul e care l am introdus in structura
i) pentru "af", am citit variabilele cerute si am introdus functia specifica in structura
j) pentru "df", am citit indexul matricei, i am dar free si am mutat toate elementele de dupa
matricea stearsa la stanga cu o pozitie
k) pentru "di", am citit indexul matricei, i am dar free si am mutat toate elementele de dupa
matricea stearsa la stanga cu o pozitie
toate acestea merg pana cand se citeste e, conditia do while ului

in main am parcurs ambele structuri si am dat free la elemente

proiect creat in noiembrie 2023
