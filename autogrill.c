#include <stdlib.h>

#define MAXQ 500000
#define VUOTO 0

/*
    Treap: albero binario di ricerca sulle posizioni (a sinistra le minori,
    a destra le maggiori) in cui ogni nodo ha una priorità casuale, e il padre
    ha sempre priorità >= dei figli. Il caso tiene l'albero bilanciato in media.
    I nodi stanno in un array e si indicano con l'indice; 0 è l'albero vuoto.
*/
typedef struct
{
    long long pos;
    int priorita;
    int sx, dx;
} Nodo;

static Nodo nodi[MAXQ + 1]; // ogni apri usa un nodo nuovo, al massimo Q
static int num_nodi;
static int radice;

void inizia(void)
{
    num_nodi = 0;
    radice = VUOTO;
}

// divide l'albero t in due: in *a le posizioni < p, in *b quelle >= p
static void dividi(int t, long long p, int *a, int *b)
{
    if (t == VUOTO)
    {
        *a = VUOTO;
        *b = VUOTO;
    }
    else if (nodi[t].pos < p)
    {
        *a = t;
        dividi(nodi[t].dx, p, &nodi[t].dx, b);
    }
    else
    {
        *b = t;
        dividi(nodi[t].sx, p, a, &nodi[t].sx);
    }
}

// unisce due alberi, sapendo che ogni posizione di a è minore di ogni posizione di b
static int unisci(int a, int b)
{
    if (a == VUOTO)
        return b;
    if (b == VUOTO)
        return a;

    if (nodi[a].priorita > nodi[b].priorita)
    {
        nodi[a].dx = unisci(nodi[a].dx, b);
        return a;
    }
    nodi[b].sx = unisci(a, nodi[b].sx);
    return b;
}

// divide l'albero attorno a p e lo ricompone con il nuovo nodo in mezzo
void apri(long long p)
{
    int a, b;
    int nuovo = ++num_nodi;

    nodi[nuovo].pos = p;
    nodi[nuovo].priorita = rand();
    nodi[nuovo].sx = VUOTO;
    nodi[nuovo].dx = VUOTO;

    dividi(radice, p, &a, &b);
    radice = unisci(unisci(a, nuovo), b);
}

// scende fino al nodo in posizione p e lo sostituisce con l'unione dei suoi figli
void chiudi(long long p)
{
    int *t = &radice;

    while (*t != VUOTO && nodi[*t].pos != p)
    {
        t = (p < nodi[*t].pos) ? &nodi[*t].sx : &nodi[*t].dx;
    }
    if (*t != VUOTO)
    {
        *t = unisci(nodi[*t].sx, nodi[*t].dx);
    }
}

/*
    Il più vicino a p può essere solo uno tra:
    - dopo: la più piccola posizione aperta >= p
    - prima: la più grande posizione aperta < p
    Si trovano entrambe con una sola discesa dalla radice (-1 = non esiste).
    A parità di distanza vince quella con il chilometro maggiore.
*/
long long chiedi(long long p)
{
    long long prima = -1, dopo = -1;
    int t = radice;

    while (t != VUOTO)
    {
        if (nodi[t].pos >= p)
        {
            dopo = nodi[t].pos;
            t = nodi[t].sx;
        }
        else
        {
            prima = nodi[t].pos;
            t = nodi[t].dx;
        }
    }

    if (prima == -1)
        return dopo;
    if (dopo == -1)
        return prima;
    return (dopo - p <= p - prima) ? dopo : prima;
}
