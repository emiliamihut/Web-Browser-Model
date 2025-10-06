# Browser WEB

## Cuprins

1. [Despre Proiect](#despre-proiect)
2. [Structuri de Date Folosite](#structuri-de-date-folosite)
   - [Lista Dublu Inlantuita cu Santinela](#lista-dublu-inlantuita-cu-santinela)
   - [Stiva](#stiva)
   - [Page Node](#page-node)
   - [Tab](#tab)
   - [Page](#page)
   - [Tab Node](#tab-node)
   - [Tab List](#tab-list)
   - [Browser](#browser)
3. [Descrierea Fiecarui Modul si Functie](#descrierea-fiecarui-modul-si-functie)
   - [Functii de Alocare si Gestionare Memorie](#functii-de-alocare-si-gestionare-memorie)
   - [Functii pentru Paginile si Taburile Browser-ului](#functii-pentru-paginile-si-taburile-browser-ului)
   - [Functii de Navigare](#functii-de-navigare)
   - [Functii de Printare](#functii-de-printare)
   - [Functii de Eliberare Memorie](#functii-de-eliberare-memorie)
4. [Descrierea Functiei main](#descrierea-functiei-main)
5. [Rezultate si Verificator de Punctaje](#rezultate-si-verificator-de-punctaje)

---

## Despre Proiect

Acest proiect implementeaza un browser web care permite utilizatorilor sa navigheze intre pagini, sa comute intre taburi si sa gestioneze istoricul de navigare. Browser-ul ofera un set complet de functionalitati pentru gestionarea taburilor si istoriei paginilor folosind stive pentru operatiunile "BACKWARD" si "FORWARD". Fiecare tab are doua stive: una pentru istoricul backward si una pentru istoricul forward.

**Caracteristici ale browserului:**
- Permite deschiderea de noi taburi.
- Permite navigarea intre pagini utilizand butoanele "BACKWARD" si "FORWARD".
- Istoricul paginilor vizitate este salvat intr-o stiva dedicata pentru fiecare tab.
- Comutarea intre taburi este posibila.
- Inchiderea taburilor.
- Navigarea la o pagina specifica pe baza ID-ului acesteia.

---

## Structuri de Date Folosite

### Lista Dublu Inlantuita cu Santinela

Lista dublu inlantuita este utilizata pentru a pastra taburile deschise. Fiecare tab este reprezentat de un nod in aceasta lista. Aceasta lista are un nod special, **sentinel**, care este folosit pentru a simplifica operatiunile de inserare si stergere a nodurilor.

- **sentinel**: Un nod special care nu contine un tab real. Acesta permite un comportament constant si sigur al listei, fara a fi nevoie de verificari suplimentare pentru operatiunile de adaugare sau stergere la inceputul si sfarsitul listei.
- Fiecare nod contine un **tab** si doua legaturi:
  - `prev`: Pointer catre nodul anterior.
  - `next`: Pointer catre nodul urmator.

### Stiva

Stiva este utilizata pentru a memora istoricul paginilor vizitate intr-un tab, fiind implementata folosind o lista simplu inlantuita.

- **top**: Reprezinta varful stivei (prima pagina din stiva).
- Functiile principale asociate stivei sunt `push` (pentru a adauga o pagina in stiva) si `pop` (pentru a scoate o pagina din stiva).

### Page Node

**page_node** este un nod care reprezinta o pagina in cadrul stivei. Fiecare nod contine:
- `p`: Pointer catre o structura **page**, care contine detaliile paginii.
- `next`: Pointer catre urmatorul nod din stiva.

Fiecare element din stiva este un nod `page_node`, care face legatura intre paginile vizitate si le pastreaza in ordine de vizitare, permitand navigarea in istoric.

### Tab

Un **tab** reprezinta o fila deschisa in browser. Fiecare tab contine:
- `id`: Identificatorul unic al tabului, utilizat pentru a-l referi in liste si comenzi.
- `currentpage`: Pointer catre pagina curenta deschisa in tab.
- `backwardstack`: Stiva care memoreaza istoricul paginilor vizitate in tab, pentru operatia "BACKWARD".
- `forwardstack`: Stiva care memoreaza paginile care au fost vizualizate in urma navigarii inapoi.

### Page

O **pagina** reprezinta o resursa web vizualizata intr-un tab. Contine:
- `id`: Identificatorul unic al paginii.
- `url`: URL-ul paginii respective.
- `description`: Descrierea paginii, alocata dinamic.

### Tab Node

Un **tab_node** este un nod din lista dublu inlantuita de taburi. Fiecare nod contine:
- `t`: Pointer catre structura `tab`, ce contine informatii despre tabul curent.
- `prev`: Pointer catre nodul precedent.
- `next`: Pointer catre nodul urmator.

### Tab List

**Tab List** reprezinta lista de taburi. Este implementata ca o lista dublu inlantuita circulara, care include:
- `sentinel`: Nodul sentinel care marcheaza inceputul si sfarsitul listei.
- `lastTabId`: Un intreg care memoreaza ID-ul ultimului tab creat.

### Browser

**Browser** este structura principala care gestioneaza taburile deschise. Contine:
- `current`: Pointer catre tabul curent activ.
- `list`: Lista de taburi, care este o lista dublu inlantuita cu nodul sentinel.

---

## Descrierea Fiecarui Modul si Functie

### Functii de Alocare si Gestionare Memorie

- **`DIE(assertion, call_description)`**:
  - Macro folosit pentru a verifica daca alocarea memoriei a esuat. In cazul unui esec, programul afiseaza un mesaj de eroare si se opreste.

- **`init_stack(stack *s)`**:
  - Initializeaza o stiva goala, setand `top` la `NULL`.

- **`push(stack *s, page *p)`**:
  - Adauga o pagina pe varful stivei. Creeaza un nod `page_node` si il plaseaza pe varful stivei.

- **`pop(stack *s)`**:
  - Scoate o pagina de pe varful stivei si returneaza pointerul catre pagina respectiva. Daca stiva este goala, returneaza `NULL`.

- **`clear_stack(stack *s)`**:
  - Elibereaza toata memoria ocupata de nodurile stivei, parcurgand stiva si eliberand fiecare nod.

- **`free_stack(stack *s)`**:
  - Elibereaza structura stivei si memoria asociata nodurilor.

### Functii pentru Paginile si Taburile Browser-ului

- **`create_page(page *p, int id, const char *url, const char *descriere)`**:
  - Creeaza o pagina noua cu un ID, URL si descriere alocate dinamic. Descrierea este copiata in memoria alocata.

- **`create_default_page(page *p)`**:
  - Creeaza o pagina implicita cu URL-ul `https://acs.pub.ro/` si descrierea `"Computer Science"`.

- **`init_tab(tab *t, int id, page *default_page)`**:
  - Initializeaza un tab cu un ID specificat si o pagina implicita. Se aloca memorie pentru stivele de istoricul backward si forward.

- **`init_tab_list(tab_list *list, page *default_page)`**:
  - Initializeaza lista de taburi, creand un tab implicit cu pagina implicita si nodul sentinel.

- **`init_browser(browser *b, page *default_page)`**:
  - Initializeaza browserul, creand lista de taburi si seteaza tabul curent la primul tab.

### Functii de Navigare

- **`new_tab(browser *b, page *default_page)`**:
  - Creeaza un tab nou si il seteaza ca tab curent. Este adaugat la lista de taburi.

- **`open_tab(browser *b, int idtab)`**:
  - Deschide un tab existent dupa ID si il seteaza ca tab curent. Daca tabul nu exista, returneaza `-1`.

- **`close_tab(browser *b)`**:
  - Inchide tabul curent si elibereaza memoria asociata acestuia. Daca tabul curent este primul tab (sentinel), returneaza `-1`.

- **`next_tab(browser *b)`**:
  - Mergi la tabul urmator. Daca suntem pe ultimul tab, ne mutam pe primul tab.

- **`prev_tab(browser *b)`**:
  - Mergi la tabul anterior. Daca suntem pe primul tab, ne mutam pe ultimul tab.

- **`open_page(browser *b, page *pages, int idpage, int nrpages)`**:
  - Deschide o pagina dupa ID in tabul curent. Daca pagina nu este gasita, returneaza `-1`.

- **`backward(browser *b)`**:
  - Mergi inapoi in istoricul paginilor vizitate. Daca nu exista pagini in istoric, returneaza `-1`.

- **`forward(browser *b)`**:
  - Mergi inainte in istoricul paginilor. Daca nu exista pagini in stiva forward, returneaza `-1`.

### Functii de Printare

- **`print_tabs(browser *b, FILE *out)`**:
  - Afiseaza ID-urile taburilor deschise si descrierea paginii curente din tabul activ.

- **`print_history(browser *b, FILE *out, int idtab)`**:
  - Afiseaza istoricul paginilor vizitate pentru un tab specific, inclusiv stiva forward in ordine inversa, pagina curenta si stiva backward.

### Functii de Eliberare Memorie

- **`free_browser(browser *b)`**:
  - Elibereaza toata memoria alocata pentru taburi, stive si pagini.

---

## Descrierea Functiei `main`

### Variabile folosite in `main`:

- **`FILE *in`**: Pointer catre fisierul de intrare `tema1.in`, care contine datele de intrare, inclusiv paginile si comenzile.
- **`FILE *out`**: Pointer catre fisierul de iesire `tema1.out`, unde vor fi afisate rezultatele.
- **`int nrpages`**: Numarul de pagini citite din fisierul de intrare.
- **`int nrcommands`**: Numarul de comenzi care vor fi procesate.
- **`page *pages`**: Pointer catre un vector de pagini, care contine toate paginile disponibile in browser.
- **`char url[NMAX], descriere[1000]`**: Variabile pentru stocarea URL-ului si descrierii paginilor citite din fisier.
- **`char command[NMAX]`**: Variabila pentru a stoca fiecare comanda citita si a o procesa.
- **`int idtab, idpage`**: Variabile pentru a stoca ID-urile taburilor si paginilor.

### Descrierea pasilor din `main`:

1. **Citirea numarului de pagini** din fisierul de intrare folosind `fscanf(in, "%d\n", &nrpages)`.
2. **Alocarea memoriei pentru pagini** utilizand `calloc(nrpages + 1, sizeof(page))` pentru a stoca toate paginile.
3. **Creearea paginilor** folosind `create_page` si citirea URL-urilor si descrierilor acestora din fisier.
4. **Crearea paginii implicite** prima din fiecare tab folosind `create_default_page`.
5. **Initializarea browserului** folosind `init_browser`, care initializeaza lista de taburi si seteaza tabul curent.
6. **Citirea comenzilor** din fisierul de intrare si executarea acestora:
   - `NEW_TAB`: Creeaza un tab nou.
   - `OPEN`: Deschide un tab existent.
   - `CLOSE`: Inchide tabul curent.
   - `PAGE`: Deschide o pagina specifica.
   - `BACKWARD` / `FORWARD`: Navigheaza in istoricul paginilor.
   - `PREV` / `NEXT`: Muta tabul curent inainte sau dupa.
   - `PRINT_HISTORY`: Afișează istoricul unui tab.
   - `PRINT`: Afișează taburile curente.
7. **Eliberarea memoriei** pentru taburi, pagini și stive folosind funcția `free_browser`.

---

## Rezultate si Verificator de Punctaje
   -= TEMA 1 SDA =-

   README: 5/5
   01.When_NoPagesProviedAndPrintIsTheOnlyOperation_Should_PrintTab0.in: 5/5
   Valgrind PASSED
   02.When_NoPagesProviedAnd3TabsOpen_Should_PrintTabs.in: 5/5
   Valgrind PASSED
   03.When_NoPagesProviedAnd3TabsOpenAnd2TabsClosed_Should_PrintTabs.in: 2/2
   Valgrind PASSED
   04.When_NoPagesProviedAnd1TabsOpenAnd2TabsClosed_Should_ReturnOnlyError.in: 2/2
   Valgrind PASSED
   05.When_NoPagesProviedAnd1TabsOpenAnd2TabsClosedAndPrint_Should_ReturnErrorAndPrintDefaultTab.in: 3/3
   Valgrind PASSED
   06.When_NoPagesProviedAnd2TabsOpenAnd1TabsClosedAndPrintAnd1TabsOpenAndPrint_Should_PrintMultipleTimes.in: 3/3
   Valgrind PASSED
   07.When_NoPagesProviedAnd2TabsOpenAndOpenAndPrint_Should_PrintInTheCorrectOrder.in: 2/2
   Valgrind PASSED
   08.When_NoPagesProvieAndOpenTabThatDoesNotExists_Should_ReturnError.in: 3/3
   Valgrind PASSED
   09.When_NoPagesProvieAndMultipleNewTabsAndOpenAndPrint_Should_PrintCorrectOrder.in: 3/3
   Valgrind PASSED
   10.When_NoTabsAndNextAndPrint_Should_PrintTabs.in: 3/3
   Valgrind PASSED
   11.When_NoTabsAndPrevAndPrint_Should_PrintTabs.in: 3/3
   Valgrind PASSED
   12.When_NewTabsAndNextAndPrint_Should_PrintTabs.in: 3/3
   Valgrind PASSED
   13.When_NewTabsAndPrevAndPrint_Should_PrintTabs.in: 3/3
   Valgrind PASSED
   14.When_NewTabsAndPrevsAndNextsAndPrint_Should_PrintTabs.in: 2/2
   Valgrind PASSED
   15.When_NewTabsAndClosesAndPrevsAndNextsAndPrint_Should_PrintTabs.in: 2/2
   Valgrind PASSED
   16.When_NewTabsAndClosesAndOpensAndPrevsAndNextsAndPrint_Should_PrintTabs.in: 2/2
   Valgrind PASSED
   17.When_PagesAndNewTabsAndClosesAndOpensAndPrevsAndNextsAndPrints_Should_PrintTabs.in: 3/3
   Valgrind PASSED
   18.When_NoPagesProviedAndPage_Should_ReturnError.in: 2/2
   Valgrind PASSED
   19.When_PagesAndPageThatDoesNotExists_Should_ReturnError.in: 2/2
   Valgrind PASSED
   20.When_PagesAndPageAndPrint_Should_PrintCurrentPage.in: 2/2
   Valgrind PASSED
   21.When_PagesAnd2NewTabsAndPageAndPrintAndPageAndPrint_Should_PrintMultipleTimes.in: 3/3
   Valgrind PASSED
   22.PrintHistory_NoPages_Basic.in: 2/2
   Valgrind PASSED
   23.PrintHistory_NoPages_Basic_Error.in: 2/2
   Valgrind PASSED
   24.PrintHistory_Pages_Basic.in: 3/3
   Valgrind PASSED
   25.Backward_NoPages_Basic_Error.in: 2/2
   Valgrind PASSED
   26.Backward_Pages_Basic.in: 2/2
   Valgrind PASSED
   27.Backward_Pages_Basic_Error.in: 3/3
   Valgrind PASSED
   28.Forward_NoPages_Basic_Error.in: 2/2
   Valgrind PASSED
   29.Forward_Pages_Basic.in: 2/2
   Valgrind PASSED
   30.Forward_Pages_Basic_Error.in: 3/3
   Valgrind PASSED
   31.ComplexTest.in: 2/2
   Valgrind PASSED
   32.ComplexTest.in: 2/2
   Valgrind PASSED
   33.ComplexTest.in: 2/2
   Valgrind PASSED
   34.ComplexTest.in: 2/2
   Valgrind PASSED
   35.ComplexTest.in: 2/2
   Valgrind PASSED
   36.ComplexTest.in: 2/2
   Valgrind PASSED
   37.ComplexTest.in: 2/2
   Valgrind PASSED
   38.ComplexTest.in: 2/2
   Valgrind PASSED

   Total: 100/100
