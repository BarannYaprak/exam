#include <unistd.h>
#include <stdlib.h>

// String uzunluğunu bulmak için
int ft_strlen(char *s) {
    int i = 0;
    while (s[i])
        i++;
    return (i);
}

// Sözlük sırası (lexicographical order) için ASCII sıralaması şart
void sort_str(char *str, int len) {
    int i = 0;
    int j;
    char temp;

    while (i < len - 1) {
        j = i + 1;
        while (j < len) {
            if (str[i] > str[j]) {
                temp = str[i];
                str[i] = str[j];
                str[j] = temp;
            }
            j++;
        }
        i++;
    }
}

// Ana özyinelemeli fonksiyon
void backtrack(char *str, char *res, int *used, int len, int depth) {
    int i;

    // Base Case: Bir permütasyon tamamlandı
    if (depth == len) {
        write(1, res, len);
        write(1, "\n", 1);
        return;
    }

    i = 0;
    while (i < len) {
        // Eğer bu karakter zaten kullanıldıysa atla
        if (used[i]) {
            i++;
            continue;
        }

        // TEKRAR EDEN KARAKTER KONTROLÜ (Aynı harfler yan yanaysa)
        // Eğer mevcut karakter bir öncekiyle aynıysa ve önceki serbest bırakılmışsa (backtrack edilmişse)
        // bu dalı atlayarak mükerrer sonuçları engelliyoruz.
        if (i > 0 && str[i] == str[i - 1] && !used[i - 1]) {
            i++;
            continue;
        }

        used[i] = 1;         // Karakteri "kullanılıyor" işaretle
        res[depth] = str[i]; // Sonuç dizisine ekle
        
        backtrack(str, res, used, len, depth + 1); // Bir sonraki derinliğe in
        
        used[i] = 0;         // Geri dönünce (backtrack) işareti kaldır
        i++;
    }
}

int main(int ac, char **av) {
    int len;
    int i;
    char *res;
    int *used;

    if (ac != 2)
        return (0);

    len = ft_strlen(av[1]);
    if (len == 0)
        return (0);

    // Önce string'i sırala (Sıralamazsan çıktı sırası yanlış olur)
    sort_str(av[1], len);

    // Bellek tahsisi
    res = malloc(sizeof(char) * (len + 1));
    used = malloc(sizeof(int) * len);
    
    // used dizisini sıfırla
    i = 0;
    while (i < len) {
        used[i] = 0;
        i++;
    }

    // Algoritmayı başlat
    backtrack(av[1], res, used, len, 0);

    // Temizlik
    free(res);
    free(used);
    return (0);
}