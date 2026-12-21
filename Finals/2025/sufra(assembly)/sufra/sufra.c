typedef struct {
    short wine[3];      
    int satsivi;        
    char *piglet[4];    
    void **friends;     
} Sufra;

int count_wine(Sufra *table) {
    return table->wine[0] + ((Sufra *)((table->friends)[1]))->wine[2];
}

int feast(Sufra *grandmas, short friends, int (*count)(Sufra *)) {
    int result = 0;
    
    while (friends > 0) {
        result += *(grandmas->piglet[2]) + grandmas->satsivi;
        friends--;
    }

    result += count(grandmas);
    return result;
}