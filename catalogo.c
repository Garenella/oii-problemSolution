#define DIM   (1 << 19)        // 524 288 celle, più del doppio di 200 000
#define MASK  (DIM - 1)
#define VUOTO (-1LL)          // nessun id valido è negativo

static long long chiavi[DIM];
static int       copie[DIM];
static int       inizializzato = 0;

static void inizializza(void)
{
    if (inizializzato) return;
    for (int i = 0; i < DIM; i++)
    {
        chiavi[i] = VUOTO;
    }
    inizializzato = 1;
    
}

//sfrutto algoritmo splitmix64
static unsigned long long hash(unsigned long long x)
{
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
}

static int trova(long long id)
{
    int i = (int) (hash((unsigned long long) id) & MASK);
    while(chiavi[i] != VUOTO && chiavi[i] != id)
    {
        i = (i + 1) & MASK;
    }
    return i;
}

void aggiungi(long long int id) {
    inizializza();
    int i = trova(id);
    if(chiavi[i] == VUOTO)
    {
        chiavi[i] = id;
    }
    copie[i]++;
}

void togli(long long int id) {
    inizializza();
    int i = trova(id);
    if(copie[i] > 0)
    {
        copie[i]--;
    }
}

int conta(long long int id) {
    inizializza();
    int i = trova(id);
    return copie[i];
}



