Descriere:
Acest program automatizeaza generarea meciurilor si a clasamentelor pentru un turneu de tip LAN Party. 
Proiectul citeste o lista de echipe si jucatori dintr-un fisier, elimina echipele cu punctajele cele mai mici pentru a ajunge la un numar de echipe care este putere a lui 2, si apoi simuleaza meciurile runda cu runda pana la marea finala. Ultimele 8 echipe sunt salvate si afisate sub forma unui clasament ordonat descrescator.
Pentru rezolvarea problemei s-au folosit urmatoarele structuri de date: Liste Simplu Inlantuite, Cozi, Stive (Stack) si Arbori Binari de Cautare .

Sructura Fisierelor
 - main.c - Fisierul sursa principal care contine codul propriu zis
 - Makefile - Contine comenzile pentru compilarea (make build) si curatarea (make clean) executabilului.
 Pentru a compila programul, rulati in bash comanda: make build
 Pentru a verifica automat toate testele, se utilizeaza scriptul: ./checker.sh

Dificultati:
 Pierderea eficientei la recalcularea mediilor de tip float in timpul turneului. (rezolvata daugand direct 1.0f la scorul echipei castigatoare.)


Imbunatatiri:
In acest moment, toata logica este in main.c . Acesta poate fi mult imbunatatit prin spargerea codului in mai multe headere si fisiere sursa