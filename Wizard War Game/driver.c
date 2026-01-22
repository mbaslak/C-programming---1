#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

typedef struct{
    char name[30];
    char magic_class[30];
    int min_damage;
    int max_damage;
    int min_mana;
    int max_mana;
}spell;

typedef struct{
    char name[30];
    char magic_class[30];
    spell spl[3];
    int health_point;
    int mana;
    int alive;
    int stats[10];
}wizard;


void duel(wizard *attacker, wizard *defender);
int calculate_score(int stats[], int n);
int spell_initialize(spell *spl);
void spell_selection(spell* spl1, spell *spl2, int size);
void shifting(int *array, int number);
int taking_value(int min, int max);


int main() {

    spell spl[100];
    wizard wz1;
    wizard wz2;
    int size;
    int i;
    int score1;
    int score2;

    srand(time(NULL));

    size = spell_initialize(spl);

    strcpy(wz1.name, "Merlin");
    strcpy(wz2.name, "Frostina");

    strcpy(wz1.magic_class, "Fire");
    strcpy(wz2.magic_class, "Ice");

    wz1.alive = 1;
    wz2.alive = 1;

    wz1.health_point = 100;
    wz2.health_point = 100;

    wz1.mana = 100;
    wz2.mana = 100;

    wz1.stats[0] = 0;
    wz1.stats[1] = 0;
    wz1.stats[2] = 0;

    wz2.stats[0] = 0;
    wz2.stats[1] = 0;
    wz2.stats[2] = 0;

    spell_selection(wz1.spl, spl, size);
    spell_selection(wz2.spl, spl, size);

    printf("Wizard Duel Begins: Merlin vs Frostina!\n");
    
    duel(&wz1, &wz2);

    score1 = calculate_score(wz1.stats, 3);
    score2 = calculate_score(wz2.stats, 3);
    
    printf("\n\n");

    printf("Battle Summary:\n");
    printf("%s —— Damage: %d | Mana Spent: %d | Recoviries: %d | Score: %d\n", wz1.name, wz1.stats[0],  wz1.stats[1],  wz1.stats[2], score1);
    printf("%s —— Damage: %d | Mana Spent: %d | Recoviries: %d | Score: %d\n",  wz2.name, wz2.stats[0],  wz2.stats[1],  wz2.stats[2], score2);

    return 0;
}

void duel(wizard *attacker, wizard *defender) {

    int cost;
    int damage;
    spell spl;
    int index;
    int recovery;
    int value;

    index = taking_value(0, 2);

    spl = attacker->spl[index];

    cost = taking_value(spl.min_mana, spl.max_mana);
   
    if(cost > attacker->mana) {

        recovery = taking_value(10, 20);
        attacker->mana += recovery;

        printf("-------------------------------------------\n");
        printf("%s is low on mana and meditates...\n", attacker->name);
        printf("%s recovers %d mana. Current mana: %d\n", attacker->name, recovery, attacker->mana);

        attacker->stats[2] += 1;

        duel(defender, attacker); /*Recursion*/

    }

    else {

        damage = taking_value(spl.min_damage, spl.max_damage);
        if(strcmp(attacker->magic_class, spl.magic_class) == 0) damage += 5;


        defender->health_point -= damage;
        attacker->mana -= cost;

        printf("-------------------------------------------\n");
        printf("%s casts %s on %s!\n", attacker->name, spl.name, defender->name);
        printf("Damage: %d | %s's HP: %d | %s's Mana: %d\n", damage, defender->name, defender->health_point, attacker->name, attacker->mana);

        attacker->stats[0] += damage;
        attacker->stats[1] += cost;

        if(defender->health_point <= 0) {
            printf("---------------------------------------\n");
            printf("Winner: %s the %s Wizard!\n", attacker->name, attacker->magic_class);
            defender->alive = 0;
        }
        else duel(defender, attacker);  /*Recursion*/
    }



    

}

int calculate_score(int stats[], int n) {

    int score;

    if(n == 3)
        score = (-3) * stats[n - 1] + calculate_score(stats, n - 1);
    else if(n == 2)
        score = stats[n - 1] + calculate_score(stats, n - 1);
    else if(n == 1)
        score = 2 * stats[n - 1] + calculate_score(stats, n - 1);
    else
        score = 0;
    
    return score;

}

int spell_initialize(spell *spl) {

    FILE *fp;
    int i;
    char string[200];
    char *str;

    fp = fopen("spellbook.txt", "r");  /*In the file, the name of the magic classes begin capital letter. (Fire, Ice)*/

    if(fp ==  NULL) {
        printf("The file has not opened.");
        exit(1);
    }

    i = 0;
    while(!feof(fp)) {
        fgets(string, 200, fp);

        str = strtok(string, ",");
        strcpy(spl[i].name, str);

        str = strtok(NULL, ",");
        strcpy(spl[i].magic_class, str);

        str = strtok(NULL, ",");
        sscanf(str, "%d", &spl[i].min_damage);

        str = strtok(NULL, ",");
        sscanf(str, "%d", &spl[i].max_damage);

        str = strtok(NULL, ",");
        sscanf(str, "%d", &spl[i].min_mana);

        str = strtok(NULL, ",");
        sscanf(str, "%d", &spl[i].max_mana);

        i++;

    }

    return i;

    fclose(fp);
}

void spell_selection(spell *spl1, spell *spl2, int number) {


    int i;
    int index[3];
    int flag;
    int j;
    int num;
    int nums[100];

    for(i = 0; i <  number; i++) nums[i]  = i;

    i = 0;
    while(i < 3) {
        num = rand() % number;
        index[i] = nums[num];

        flag = 0;
        for(j = 0; j < i; j++) {
            if(index[i] == index[j]) {
                flag = 1;
            }
        }

        if(flag == 0) {
            i++;
            shifting(nums, number);
            number--;
        }
    }

    spl1[0] = spl2[index[0]];
    spl1[1] = spl2[index[1]];
    spl1[2] = spl2[index[2]];


}

void shifting(int *array, int number) {

    int i;

    for(i = 0; i < number - 1; i++) {
        array[i]  = array[i + 1];
    }
}


int taking_value(int min, int max) {
    int value;
    
    value = rand() % (max + 1 - min) + min;

    return value;
}


