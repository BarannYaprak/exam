#include<fcntl.h>
#include<stdio.h>
#include<unistd.h>
#include<stdlib.h>
// int main()
// {
// 	char *s = malloc(1000);
// 	int bytes = 0;
// 	int buf = 0;
// 	char *head = s;
// 	while (1)
// 	{
// 		bytes = read(0, s, 5);
// 		buf += bytes;
// 		if (*(s + (buf - 1)) == '\n')
// 		{
// 			printf("input alindi\n");
// 			s + buf;
// 			buf = 0;
// 		}
// 		else if (bytes == 0)
// 		{
// 			printf("cikis yap\n");
// 			return (0);
// 		}
// 		else if (bytes == -1)
// 		{
// 			printf("hata var\n");
// 			return (0);
// 		}
// 	}
// }


#include <stdio.h>
#include <unistd.h>

int main(void)
{
    char s[1024];
    int bytes;

    while (1)
    {
        bytes = read(0, s, 5);

        if (bytes > 0)
        {
            if (s[bytes - 1] == '\n')
            {
                printf("input alindi\n");
                // döngüye devam, yeni input bekle
            }
        }
        else if (bytes == 0)
        {
            printf("cikis yap\n");
            return 0;
        }
        else
        {
            printf("hata var\n");
            return 0;
        }
    }
}