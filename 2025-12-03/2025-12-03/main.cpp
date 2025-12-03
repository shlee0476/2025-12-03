#pragma warning(disable:4996)
#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <string.h> // 문자열 관련 함수 사용을 위해 포함


/* clear_input_buffer 함수는 입력 버퍼에 남아있는 개행 문자나 E0F까지의 모든 문자를 읽어서 버린다.
 * 입력 버퍼(stdin)에 남아있는 개행 문자('\n')나 EOF까지의 모든 문자를 읽어서 버립니다.
 * 주로 scanf()를 사용한 후, 다음에 오는 fgets()나 getchar()가
 * 이전 입력에서 남긴 개행 문자를 바로 읽어버리는 것을 방지하기 위해 사용됩니다.
 */
void clear_input_buffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
    {
        ; // 아무 작업도 하지 않고 버퍼의 문자를 읽어 버린다. 
    }
}

int main(void)
{
    // --- 변수 선언 ---
    char str1[100];     // 첫 번째 문자열 (최대 99자)
    char str2[100];     // 두 번째 문자열 (최대 99자)
    char copy[100];     // 문자열 복사본 저장용
    char sentence[200]; // 공백 포함 문장 저장용
    char temp[200];     // strtok() 사용을 위해 원본을 복사할 임시 배열

    char* pos;          // strchr, strstr의 결과 주소(포인터) 저장용
    char ch;            // strchr 검색 대상 문자 저장용

    // 포인터 변수 초기화
    char* p_str1 = str1;
    char* p_str2 = str2;
    char* p_copy = copy;
    char* p_sentence = sentence;
    char* p_temp = temp;

    // 초기 문자열 입력 
    printf("Enter first string (no spaces): ");
    scanf("%99s", p_str1);

    printf("Enter second string (no spaces): ");
    scanf("%99s", p_str2);

    printf("\n--- Printed strings (using puts) ---\n");
    puts(p_str1);
    puts(p_str2);

    // 무슨 일을 하는 부분인지 작성
    // str1의 길이와 str2의 길이를 strlen() 함수를 사용하여 계산하고 출력합니다.
    printf("\n--- strlen practice ---\n");
    printf("Length of str1: %zu\n", strlen(p_str1));
    printf("Length of str2: %zu\n", strlen(p_str2));

    // 직전의 scanf() 입력에서 남긴 개행문자('\n')를 제거하여 다음에 오는 fgets()가 정상적으로 새로운 한 줄을 입력받을 수 있도록 버퍼를 비운다.
    clear_input_buffer();

    // 문장 입력
    printf("\nEnter one sentence (can include spaces): ");
    fgets(p_sentence, sizeof(sentence), stdin);
    printf("\nYou entered (sentence) = ");
    puts(p_sentence);

    // p_str1이 가리키는 문자열을 p_copy가 가리키는 메모리 공간으로 복사합니다.
    printf("\n--- Practice #1: strcpy ---\n");
    strcpy(p_copy, p_str1);
    printf("copy = ");
    puts(p_copy);

    // Practice #2: strcat(문자열 연결)
    printf("\n--- Practice #2: strcat ---\n");
    // 문자열 연결 전에, str1 배열에 str1과 str2의 길이를 합한 문자열을 저장할 공간이 충분한지 확인합니다.
    if ((strlen(p_str1) + strlen(p_str2)) < sizeof(str1)) {
        // str1의 문자열 끝에 str2의 문자열을 연결하여 str1에 저장합니다.
        strcat(p_str1, p_str2);
        printf("After concatenation, str1 = ");
        puts(p_str1);
    }
    else {
        printf("str1 buffer is too small; cannot perform strcat!\n");
    }

    printf("\n--- Practice #3: strcmp ---\n");
    // p_str1과 p_str2가 가리키는 문자열을 사전 순서를 비교한다.
    int cmp = strcmp(p_str1, p_str2);
    if (cmp == 0) {
        printf("str1 and str2 are equal.\n");
    }
    else if (cmp < 0) {
        printf("In lexicographical order, str1 comes before str2.\n");
    }
    else { // cmp > 0
        printf("In lexicographical order, str1 comes after str2.\n");
    }


    printf("\n--- Practice #4: strchr ---\n");
    printf("\nEnter a character to search for: ");
    // 검색할 문자를 입력받고 %c 앞에 공백을 넣어 앞서 남은 개행문자를 무시한다.
    scanf("%c", &ch);

    // p_str1 문자열에서 ch 문자를 찾습니다. 찾으면 해당 문자의 주소를 반환한다.
    pos = strchr(p_str1, ch);

    if (pos != NULL) {
        // (long)(pos - p_str1)는 주소값의 차이를 계산하여 문자가 발견된 0-기반 인덱스를 구한다.
        printf("'%c' is at index %ld (0-based) in str1.\n",
            ch, (long)(pos - p_str1));
    }
    else {
        printf("'%c' is not found in str1.\n", ch);
    }

    printf("\n--- Practice #5: strstr ---\n");
    // p_sentence 문자열에서 p_str2 문자열과 일치하는 첫 번째 부분 문자열을 찾습니다.
    // 찾으면 그 부분 문자열의 시작 주소를 반환합니다.
    pos = strstr(p_sentence, p_str2);

    if (pos != NULL) {
        printf("Found \"%s\" inside sentence.\n",
            p_str2);
        printf("Substring starting from the found position: ");
        // 찾은 부분 문자열부터 문장의 끝까지 출력합니다.
        puts(pos);
    }
    else {
        printf("Could not find \"%s\" in sentence.\n",
            p_str2);
    }

    printf("\n--- Practice #6: strtok: split sentence by spaces ---\n");

    // strtok() 함수는 토큰을 찾을 때 구분자를 널 문자('\0')로 덮어쓰면서 원본 문자열을 변경합니다.
    // 원본 문장(p_sentence)을 보존하고 토큰화 작업을 수행하기 위해 p_temp에 복사하여 사용합니다.

    // p_sentence 원본을 p_temp에 복사
    strcpy(p_temp, p_sentence);

    // p_temp 문자열을 공백(" ")을 구분자로 사용하여 첫 번째 토큰을 추출합니다.
    char* token = strtok(p_temp, " ");
    int i = 1;
    while (token != NULL) {
        printf("Token %d: ", i++);
        puts(token);
        // 다음 토큰을 얻기 위해 첫 번째 인수에 NULL을 전달하고 strtok는 내부적으로 이전 위치를 기억합니다.
        token = strtok(NULL, " ");
    }

    // ---------------------------------------------

    printf("\nProgram finished.\n");
    return 0;
}