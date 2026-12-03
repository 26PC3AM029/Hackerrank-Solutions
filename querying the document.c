#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include<assert.h>
#define MAX_CHARACTERS 1005
#define MAX_PARAGRAPHS 5

char* kth_word_in_mth_sentence_of_nth_paragraph(char**** document, int k, int m, int n) {
    return document[n - 1][m - 1][k - 1];
}

char** kth_sentence_in_mth_paragraph(char**** document, int k, int m) {
    return document[m - 1][k - 1];
}

char*** kth_paragraph(char**** document, int k) {
    return document[k - 1];
}

char**** get_document(char* text) {
    int para_count = 0;
    char**** doc = NULL;

    char* para_start = text;
    int len = (int)strlen(text);

    for (int i = 0; i <= len; i++) {
        if (text[i] == '\n' || text[i] == '\0') {
            int para_len = i - (int)(para_start - text);
            char* para_str = (char*)malloc((size_t)para_len + 1);
            memcpy(para_str, para_start, (size_t)para_len);
            para_str[para_len] = '\0';

            // Split paragraph into sentences by '.'
            int sent_count = 0;
            char*** sentences = NULL;
            char* sent_start = para_str;

            for (int j = 0; para_str[j] != '\0'; j++) {
                if (para_str[j] == '.') {
                    int sent_len = j - (int)(sent_start - para_str);
                    char* sent_str = (char*)malloc((size_t)sent_len + 1);
                    memcpy(sent_str, sent_start, (size_t)sent_len);
                    sent_str[sent_len] = '\0';

                    // Split sentence into words by ' '
                    int word_count = 0;
                    char** words = NULL;
                    char* token = strtok(sent_str, " ");
                    while (token != NULL) {
                        char* word = (char*)malloc(strlen(token) + 1);
                        strcpy(word, token);

                        words = (char**)realloc(words, sizeof(char*) * (size_t)(word_count + 1));
                        words[word_count++] = word;

                        token = strtok(NULL, " ");
                    }

                    sentences = (char***)realloc(sentences, sizeof(char**) * (size_t)(sent_count + 1));
                    sentences[sent_count++] = words;

                    free(sent_str);
                    sent_start = para_str + j + 1;
                }
            }

            doc = (char****)realloc(doc, sizeof(char***) * (size_t)(para_count + 1));
            doc[para_count++] = sentences;

            free(para_str);
            if (text[i] == '\0') {
                break;
            }
            para_start = text + i + 1;
        }
    }

    return doc;
}

char* get_input_text() {	
    int paragraph_count;
    scanf("%d", &paragraph_count);

    char p[MAX_PARAGRAPHS][MAX_CHARACTERS], doc[MAX_CHARACTERS];
    memset(doc, 0, sizeof(doc));
    getchar();
    for (int i = 0; i < paragraph_count; i++) {
        scanf("%[^\n]%*c", p[i]);
        strcat(doc, p[i]);
        if (i != paragraph_count - 1)
            strcat(doc, "\n");
    }

    char* returnDoc = (char*)malloc((strlen (doc)+1) * (sizeof(char)));
    strcpy(returnDoc, doc);
    return returnDoc;
}

void print_word(char* word) {
    printf("%s", word);
}

void print_sentence(char** sentence) {
    int word_count;
    scanf("%d", &word_count);
    for(int i = 0; i < word_count; i++){
        printf("%s", sentence[i]);
        if( i != word_count - 1)
            printf(" ");
    }
} 

void print_paragraph(char*** paragraph) {
    int sentence_count;
    scanf("%d", &sentence_count);
    for (int i = 0; i < sentence_count; i++) {
        print_sentence(*(paragraph + i));
        printf(".");
    }
}

int main() 
{
    char* text = get_input_text();
    char**** document = get_document(text);

    int q;
    scanf("%d", &q);

    while (q--) {
        int type;
        scanf("%d", &type);

        if (type == 3){
            int k, m, n;
            scanf("%d %d %d", &k, &m, &n);
            char* word = kth_word_in_mth_sentence_of_nth_paragraph(document, k, m, n);
            print_word(word);
        }

        else if (type == 2){
            int k, m;
            scanf("%d %d", &k, &m);
            char** sentence = kth_sentence_in_mth_paragraph(document, k, m);
            print_sentence(sentence);
        }

        else{
            int k;
            scanf("%d", &k);
            char*** paragraph = kth_paragraph(document, k);
            print_paragraph(paragraph);
        }
        printf("\n");
    }     
}
