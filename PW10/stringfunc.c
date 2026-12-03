#include "stringfunc.h"
#include <stdio.h>

#define MAX_CHARS 512
#define MAX_WORDS 4096
#define MAX_WORD_BYTES 128
#define MAX_WORD_CHARS 128

// чтение символа из stdin
static int read_utf8_stdin(FILE *in, char raw_bytes[5], unsigned long *out_code)
{
    if (in == NULL || raw_bytes == NULL || out_code == NULL)
    {
        return ERR_READ_DATA;
    }

    int c0 = fgetc(in);
    if (c0 == EOF)
    {
        return ERR_READ_DATA;
    }

    unsigned char b0 = (unsigned char)c0;
    int expected_len = 0;   // сколько байтов символ
    unsigned long code = 0; // итоговый номер utf-8

    // определяем длину символа по старшим битам первого байта
    if ((b0 & 0x80) == 0x00) // 1 байт
    {
        expected_len = 1;
        code = b0;
    }
    else if ((b0 & 0xE0) == 0xC0) // 2 байта
    {
        if (b0 < 0xC2) // запрещены т.к можно закодировать одним байтом
        {
            return ERR_READ_DATA;
        }
        expected_len = 2;
        code = b0 & 0x1F;
    }
    else if ((b0 & 0xF0) == 0xE0) // 3 байта
    {
        expected_len = 3;
        code = b0 & 0x0F;
    }
    else
    {
        return ERR_READ_DATA;
    }

    raw_bytes[0] = (char)b0;
    for (int i = 1; i < expected_len; i++)
    {
        int ci = fgetc(in);
        if (ci == EOF)
        {
            return ERR_READ_DATA;
        }

        unsigned char bi = (unsigned char)ci;
        if ((bi & 0xC0) != 0x80)
        { // проверка на смещение
            return ERR_READ_DATA;
        }
        code = (code << 6) | (bi & 0x3F); // склеивает уже существующие биты с новыми 6 полезными
        raw_bytes[i] = (char)bi;
    }

    // финальные проверки
    if ((expected_len == 3 && code < 0x800) ||
        (expected_len == 4 && code < 0x10000) || // защита от заполнением пустых битов
        (code >= 0xD800 && code <= 0xDFFF) ||    // этот диапазон запрещено кодировать в utf-8
        (code > 0x10FFFF))                       // граница юникода
    {
        return ERR_READ_DATA;
    }

    raw_bytes[expected_len] = '\0';
    *out_code = code;

    return SUCCESS;
}

// копирует буфер байтов символа
static void copy_raw(char dst[5], const char src[5])
{
    for (int i = 0; i < 5; i++)
    {
        dst[i] = src[i];
    }
}

// сортировка массивов по возрастанию кода символа
static void sort_char_arrays(unsigned long codes[], char raws[][5], size_t counts[], size_t size)
{
    for (size_t i = 1; i < size; i++)
    {
        unsigned long key_code = codes[i];
        size_t key_count = counts[i];
        char key_raw[5];
        copy_raw(key_raw, raws[i]);

        size_t j = i;
        while (j > 0 && codes[j - 1] > key_code)
        {
            codes[j] = codes[j - 1];
            counts[j] = counts[j - 1];
            copy_raw(raws[j], raws[j - 1]);
            j--;
        }

        codes[j] = key_code;
        counts[j] = key_count;
        copy_raw(raws[j], key_raw);
    }
}

// Функция 1: посчитать, сколько раз каждый символ встречается во входном тексте
// Порядок вывода по возрастанию числового кода символа
int task_1(FILE *in)
{
    unsigned long codes[MAX_CHARS];
    char raws[MAX_CHARS][5];
    size_t counts[MAX_CHARS];
    size_t size = 0;

    unsigned long code;
    char raw[5];

    while ((read_utf8_stdin(in, raw, &code)) == SUCCESS)
    {
        // Ищем, встречался ли этот символ ранее
        size_t found_idx = size;
        for (size_t i = 0; i < size; i++)
        {
            if (codes[i] == code)
            {
                found_idx = i;
                break;
            }
        }

        if (found_idx < size)
        {
            counts[found_idx]++;
        }
        else
        {
            if (size >= MAX_CHARS)
            {
                return ERR_READ_DATA;
            }

            codes[size] = code;
            copy_raw(raws[size], raw);
            counts[size] = 1;
            size++;
        }
    }

    // Сортируем по возрастанию числового кода
    sort_char_arrays(codes, raws, counts, size);

    // Выводим результат
    for (size_t i = 0; i < size; i++)
    {
        if (codes[i] == '\n')
        {
            printf("\\n\t%zu\n", counts[i]);
        }
        else if (codes[i] == '\t')
        {
            printf("\\t\t%zu\n", counts[i]);
        }
        else if (codes[i] == '\r')
        {
            printf("\\r\t%zu\n", counts[i]);
        }
        else
        {
            printf("%s\t%zu\n", raws[i], counts[i]);
        }
    }

    return SUCCESS;
}

// Проверка, является ли символ цифрой
static int is_digit(unsigned long code)
{
    return (code >= '0' && code <= '9');
}

// является ли символ буквой в кодировке utf-8
static int is_letter(unsigned long code)
{
    // Латиница
    if ((code >= 'A' && code <= 'Z') || (code >= 'a' && code <= 'z'))
    {
        return 1;
    }
    // Кириллица
    if ((code >= 0x0410 && code <= 0x044F) || code == 0x0401 || code == 0x0451)
    {
        return 1;
    }
    return 0;
}

// Функция 2/10: Подсчитать количество букв в каждом втором базовом слове.
int task_2_10(FILE *in)
{
    unsigned long code;
    char raw[5];

    int in_word = 0;          // находимся ли мы сейчас внутри базового слова
    size_t word_index = 0;    // Порядковый номер текущего слова
    size_t total_letters = 0; // Итоговая сумма букв в чётных словах

    while ((read_utf8_stdin(in, raw, &code)) == SUCCESS)
    {
        int letter = is_letter(code);
        int digit = is_digit(code);

        if (letter || digit)
        {
            // Началось новое базовое слово
            if (!in_word)
            {
                in_word = 1;
                word_index++;
            }

            if ((word_index % 2 == 0) && letter)
            {
                total_letters++;
            }
        }
        else
        {
            // Встречен разделитель — слово закончилось
            in_word = 0;
        }
    }

    printf("%zu\n", total_letters);
    return SUCCESS;
}

// функция копирования строки
static void copy_cstr(char *dst, const char *src)
{
    size_t i = 0;
    while (src[i] != '\0')
    {
        dst[i] = src[i];
        i++;
    }
    dst[i] = '\0';
}

// функция сравнения двух слов
// (сравнение значений unsigned char от первого байта к последнему).
// Возвращает: < 0 если a < b; 0 если a == b; > 0 если a > b.
static int compare_words_bytewise(const char *a, const char *b)
{
    size_t i = 0;
    while (a[i] != '\0' && b[i] != '\0')
    {
        unsigned char ua = (unsigned char)a[i];
        unsigned char ub = (unsigned char)b[i];
        if (ua != ub)
        {
            return (ua < ub) ? -1 : 1;
        }
        i++;
    }
    if (a[i] == b[i])
    {
        return 0;
    }
    return (a[i] == '\0') ? -1 : 1;
}

// сортировка массива слов вставками
static void sort_words(char words[][MAX_WORD_BYTES], size_t count)
{
    char key[MAX_WORD_BYTES];
    for (size_t i = 1; i < count; i++)
    {
        copy_cstr(key, words[i]);
        size_t j = i;
        while (j > 0 && compare_words_bytewise(words[j - 1], key) > 0)
        {
            copy_cstr(words[j], words[j - 1]);
            j--;
        }
        copy_cstr(words[j], key);
    }
}

// Функция 3/5: Отсортировать все базовые слова текста в порядке возрастания
int task_3_5(FILE *in)
{
    char words[MAX_WORDS][MAX_WORD_BYTES];
    size_t word_count = 0;

    char current_word[MAX_WORD_BYTES];
    size_t cur_byte_len = 0;
    int in_word = 0;

    unsigned long code;
    char raw[5];

    while ((read_utf8_stdin(in, raw, &code)) == SUCCESS)
    {
        if (is_letter(code) || is_digit(code))
        {
            in_word = 1;
            // Дописываем байты текущего символа в буфер слова
            for (int k = 0; raw[k] != '\0'; k++)
            {
                if (cur_byte_len + 1 >= MAX_WORD_BYTES)
                {
                    return ERR_READ_DATA; // Слово превысило размер буфера
                }
                current_word[cur_byte_len++] = raw[k];
            }
        }
        else if (in_word)
        {
            // Слово закончилось, сохраняем его в общий массив
            if (word_count >= MAX_WORDS)
            {
                return ERR_READ_DATA; // Превышен лимит количества слов
            }
            current_word[cur_byte_len] = '\0';
            copy_cstr(words[word_count], current_word);
            word_count++;

            cur_byte_len = 0;
            in_word = 0;
        }
    }

    // Если текст закончился прямо на слове (без разделителя перед EOF)
    if (in_word)
    {
        if (word_count >= MAX_WORDS)
        {
            return ERR_READ_DATA;
        }
        current_word[cur_byte_len] = '\0';
        copy_cstr(words[word_count], current_word);
        word_count++;
    }

    // Сортируем слова и выводим по одному в строке 
    sort_words(words, word_count);

    for (size_t i = 0; i < word_count; i++)
    {
        printf("%s\n", words[i]);
    }

    return SUCCESS;
}

// обработка и печать одного базового слова 
static void print_first_half(char word_chars[][5], size_t char_count)
{
    if (char_count == 0)
    {
        return;
    }

    size_t keep_len = (char_count + 1) / 2;

    for (size_t i = 0; i < keep_len; i++)
    {
        printf("%s", word_chars[i]);
    }
}

// Функция 4/8: Разделить слово на две части и оставить большую часть.
int task_4_8(FILE *in)
{
    char word_chars[MAX_WORD_CHARS][5];
    size_t char_count = 0;

    unsigned long code;
    char raw[5];

    while ((read_utf8_stdin(in, raw, &code)) == SUCCESS)
    {
        if (is_letter(code) || is_digit(code))
        {
            if (char_count >= MAX_WORD_CHARS)
            {
                return ERR_READ_DATA; // Слово превысило максимальную длину
            }
            copy_raw(word_chars[char_count], raw);
            char_count++;
        }
        else
        {
            // Если перед разделителем слово, выводим его первую половину 
            if (char_count > 0)
            {
                print_first_half(word_chars, char_count);
                char_count = 0;
            }
            // Сам разделитель выводим без изменений 
            printf("%s", raw);
        }
    }

    // Если файл закончился словом без разделителя в конце 
    if (char_count > 0)
    {
        print_first_half(word_chars, char_count);
    }

    return SUCCESS;
}