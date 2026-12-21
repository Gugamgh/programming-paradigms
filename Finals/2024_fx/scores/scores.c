#define ELEM(src) (*((Score **)((char *)src.scores + 3)))

typedef struct {
    char offset;
    short scores[3];
    char lateHours;
    char otherActivities[12];
} Score;

typedef short (*ScoreFn)(short[3]);

char score(Score *data, int numScores, ScoreFn fn) {
    short total = 0;

    for (int i = 0; i < numScores; i++) {
        total += fn(ELEM(data[i])->scores);
    }

    return total;
}

