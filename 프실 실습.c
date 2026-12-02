#include <stdio.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_RELATIONS 20
#define SAVE_FILE "reading_journal.txt"

typedef struct {
    char first[80];
    char second[80];
    char type[80];
    char note[300];
} Relation;

typedef struct {
    char title[160];
    char author[100];
    int status;  // 1: 읽을 예정, 2: 읽는 중, 3: 완독
    int rating;  // 0: 미평가
    char note[500];
    Relation relations[MAX_RELATIONS];
    int relationCount;
} Book;

Book books[MAX_BOOKS];
int bookCount = 0;
const char statusNames[4][24] = {"", "읽을 예정", "읽는 중", "완독"};

// 문자열 한 줄을 읽고 마지막 줄바꿈을 지운다.
// 긴 줄의 남은 글자는 비워서 다음 입력에 섞이지 않게 한다.
int readLine(FILE *input, char text[], int size) {
    if (fgets(text, size, input) == NULL) {
        return 0;
    }

    int length = (int)strlen(text);
    if (length > 0 && text[length - 1] == '\n') {
        text[length - 1] = '\0';
        return 1;
    }

    int ch = fgetc(input);
    if (ch == '\n' || feof(input)) {
        return 1;
    }
    while (ch != '\n' && ch != EOF) {
        ch = fgetc(input);
    }
    return 0;
}

// 숫자 하나를 읽는다. 실패를 뜻하는 -1은 메뉴에서 쓰지 않는 값이다.
int readNumber(FILE *input, int min, int max) {
    char line[32];
    int number;
    char extra;

    if (readLine(input, line, sizeof(line))) {
        // 숫자 뒤에 다른 문자가 있으면 변환 개수가 2가 된다.
        if (sscanf(line, "%4d %c", &number, &extra) == 1 &&
            number >= min && number <= max) {
            return number;
        }
    }
    return -1;
}

int askNumber(const char prompt[], int min, int max) {
    printf("%s", prompt);
    int number = readNumber(stdin, min, max);
    if (number == -1 && !feof(stdin)) {
        printf("%d~%d 사이의 숫자를 입력해 주세요.\n", min, max);
    }
    return number;
}

int askText(const char prompt[], char text[], int size, int required) {
    printf("%s", prompt);
    if (!readLine(stdin, text, size)) {
        puts("입력이 너무 길거나 끝났습니다.");
        return 0;
    }
    // 맨 앞부터 공백과 탭만 이어졌다면 빈 입력으로 본다.
    if (text[strspn(text, " \t")] == '\0') {
        text[0] = '\0';
        if (required) {
            puts("내용을 입력해 주세요.");
            return 0;
        }
    }
    return 1;
}

void printBook(int index) {
    printf("%d. %s / %s [%s]\n", index + 1, books[index].title,
           books[index].author, statusNames[books[index].status]);
}

void showBooks(void) {
    if (bookCount == 0) {
        puts("등록된 책이 없습니다.");
    }
    for (int i = 0; i < bookCount; i++) {
        printBook(i);
    }
}

void addBook(void) {
    if (bookCount == MAX_BOOKS) {
        puts("책장이 가득 찼습니다.");
        return;
    }

    Book newBook = {0};
    if (askText("제목: ", newBook.title, sizeof(newBook.title), 1) &&
        askText("저자: ", newBook.author, sizeof(newBook.author), 1)) {
        newBook.status = 1;
        books[bookCount] = newBook;
        bookCount++;
        puts("책을 등록했습니다.");
    }
}

void searchBooks(void) {
    char keyword[160];
    int found = 0;

    if (!askText("제목 또는 저자 검색: ", keyword, sizeof(keyword), 1)) {
        return;
    }
    for (int i = 0; i < bookCount; i++) {
        if (strstr(books[i].title, keyword) || strstr(books[i].author, keyword)) {
            printBook(i);
            found = 1;
        }
    }
    if (!found) {
        puts("검색 결과가 없습니다.");
    }
}

void editBookInfo(int index) {
    char title[160];
    char author[100];

    if (askText("새 제목: ", title, sizeof(title), 1) &&
        askText("새 저자: ", author, sizeof(author), 1)) {
        strcpy(books[index].title, title);
        strcpy(books[index].author, author);
        puts("제목과 저자를 수정했습니다.");
    }
}

void editRecord(int index) {
    char note[500];
    int status = askNumber("1. 읽을 예정  2. 읽는 중  3. 완독: ", 1, 3);
    if (status == -1) {
        return;
    }
    int rating = askNumber("별점 (0: 미평가, 1~5점): ", 0, 5);
    if (rating == -1 ||
        !askText("한 줄 감상 (빈 줄이면 유지): ", note, sizeof(note), 0)) {
        return;
    }

    books[index].status = status;
    books[index].rating = rating;
    if (note[0] != '\0') {
        strcpy(books[index].note, note);
    }
    puts("독서 기록을 수정했습니다.");
}

void showRelations(int index) {
    puts("\n[등장인물 관계]");
    if (books[index].relationCount == 0) {
        puts("아직 기록한 관계가 없습니다.");
    }
    for (int i = 0; i < books[index].relationCount; i++) {
        Relation relation = books[index].relations[i];
        printf("%d. %s --[%s]--> %s\n", i + 1, relation.first,
               relation.type, relation.second);
        if (relation.note[0] != '\0') {
            printf("   메모: %s\n", relation.note);
        }
    }
}

void editRelation(int index, int position) {
    Relation relation = {0};

    if (!askText("첫 번째 인물: ", relation.first, sizeof(relation.first), 1) ||
        !askText("두 번째 인물: ", relation.second, sizeof(relation.second), 1)) {
        return;
    }
    if (strcmp(relation.first, relation.second) == 0) {
        puts("서로 다른 인물의 이름을 입력해 주세요.");
        return;
    }
    if (!askText("관계 (예: 친구, 스승): ", relation.type, sizeof(relation.type), 1) ||
        !askText("관계 메모 (생략 가능): ", relation.note, sizeof(relation.note), 0)) {
        return;
    }

    books[index].relations[position] = relation;
    // 현재 개수와 인덱스가 같으면 첫 빈 칸에 새 관계를 넣은 것이다.
    if (position == books[index].relationCount) {
        books[index].relationCount++;
    }
    puts("관계를 기록했습니다.");
}

void deleteRelation(int index, int position) {
    for (int i = position; i < books[index].relationCount - 1; i++) {
        books[index].relations[i] = books[index].relations[i + 1];
    }
    books[index].relationCount--;
    puts("관계를 삭제했습니다.");
}

void manageRelations(int index) {
    while (!feof(stdin) && !ferror(stdin)) {
        showRelations(index);
        puts("1. 추가  2. 수정  3. 삭제  0. 돌아가기");
        int menu = askNumber("선택: ", 0, 3);
        int count = books[index].relationCount;

        if (menu == 0) {
            return;
        }
        if (menu == 1) {
            if (count < MAX_RELATIONS) {
                editRelation(index, count);
            } else {
                puts("한 권에 관계를 최대 20개까지 기록할 수 있습니다.");
            }
        }
        if ((menu == 2 || menu == 3) && count > 0) {
            int number = askNumber("관계 번호 (0: 취소): ", 0, count);
            if (number > 0 && menu == 2) {
                editRelation(index, number - 1);
            }
            if (number > 0 && menu == 3) {
                deleteRelation(index, number - 1);
            }
        }
    }
}

void deleteBook(int index) {
    for (int i = index; i < bookCount - 1; i++) {
        books[i] = books[i + 1];
    }
    bookCount--;
    puts("책을 삭제했습니다.");
}

void openBook(int index) {
    while (!feof(stdin) && !ferror(stdin)) {
        puts("\n[독서 기록]");
        printBook(index);
        if (books[index].rating == 0) {
            puts("별점: 미평가");
        } else {
            printf("별점: %d/5\n", books[index].rating);
        }
        if (books[index].note[0] == '\0') {
            puts("한 줄 감상: 기록 없음");
        } else {
            printf("한 줄 감상: %s\n", books[index].note);
        }
        showRelations(index);
        puts("1. 독서 기록 수정  2. 관계 관리  3. 제목·저자 수정");
        puts("4. 감상 지우기  5. 책 삭제  0. 돌아가기");

        switch (askNumber("선택: ", 0, 5)) {
            case 0:
                return;
            case 1:
                editRecord(index);
                break;
            case 2:
                manageRelations(index);
                break;
            case 3:
                editBookInfo(index);
                break;
            case 4:
                books[index].note[0] = '\0';
                break;
            case 5:
                if (askNumber("책과 관계를 함께 삭제할까요? (1: 삭제, 0: 취소): ", 0, 1) == 1) {
                    deleteBook(index);
                    return;
                }
                break;
        }
    }
}

void showStats(void) {
    int counts[4] = {0};
    for (int i = 0; i < bookCount; i++) {
        counts[books[i].status]++;
    }

    printf("\n[독서 현황] 총 %d권\n", bookCount);
    for (int status = 1; status <= 3; status++) {
        printf("%s: %d권\n", statusNames[status], counts[status]);
    }
    if (bookCount > 0) {
        printf("완독률: %.1f%%\n", 100.0 * counts[3] / bookCount);
    }
}

// 기존 저장 파일과 호환되도록 파일 안에서는 상태를 0~2로 기록한다.
int saveJournal(void) {
    FILE *file = fopen(SAVE_FILE, "w");
    if (file == NULL) {
        puts("저장 파일을 열 수 없습니다.");
        return 0;
    }

    fprintf(file, "%d\n", bookCount);
    for (int i = 0; i < bookCount; i++) {
        Book book = books[i];
        fprintf(file, "%s\n%s\n%d\n%d\n%s\n%d\n", book.title, book.author,
                book.status - 1, book.rating, book.note, book.relationCount);

        for (int j = 0; j < book.relationCount; j++) {
            Relation relation = book.relations[j];
            fprintf(file, "%s\n%s\n%s\n%s\n", relation.first, relation.second,
                    relation.type, relation.note);
        }
    }
    int failed = ferror(file);
    if (fclose(file) == EOF || failed) {
        puts("저장하지 못했습니다.");
        return 0;
    }
    puts("독서 기록을 저장했습니다.");
    return 1;
}

int readSavedBook(FILE *file, int index) {
    Book book = {0};

    if (!readLine(file, book.title, sizeof(book.title)) ||
        !readLine(file, book.author, sizeof(book.author))) {
        return 0;
    }
    book.status = readNumber(file, 0, 2) + 1;
    book.rating = readNumber(file, 0, 5);
    if (book.status == 0 || book.rating == -1 ||
        !readLine(file, book.note, sizeof(book.note))) {
        return 0;
    }
    book.relationCount = readNumber(file, 0, MAX_RELATIONS);
    if (book.relationCount == -1) {
        return 0;
    }

    for (int j = 0; j < book.relationCount; j++) {
        Relation relation = {0};
        if (!readLine(file, relation.first, sizeof(relation.first)) ||
            !readLine(file, relation.second, sizeof(relation.second)) ||
            !readLine(file, relation.type, sizeof(relation.type)) ||
            !readLine(file, relation.note, sizeof(relation.note))) {
            return 0;
        }
        book.relations[j] = relation;
    }
    books[index] = book;
    return 1;
}

int loadJournal(void) {
    FILE *file = fopen(SAVE_FILE, "r");
    if (file == NULL) {
        return 1;  // 첫 실행처럼 읽을 파일이 없으면 빈 책장으로 시작한다.
    }

    int count = readNumber(file, 0, MAX_BOOKS);
    if (count == -1) {
        fclose(file);
        return 0;
    }
    for (int i = 0; i < count; i++) {
        if (!readSavedBook(file, i)) {
            fclose(file);
            return 0;
        }
    }

    int valid = fgetc(file) == EOF && !ferror(file);
    fclose(file);
    if (!valid) {
        return 0;
    }
    bookCount = count;
    printf("저장된 독서 기록 %d권을 불러왔습니다.\n", bookCount);
    return 1;
}

int main(void) {
    if (!loadJournal()) {
        puts("저장 파일의 형식을 읽을 수 없습니다. 기존 파일을 보존하고 종료합니다.");
        return 1;
    }

    while (!feof(stdin) && !ferror(stdin)) {
        puts("\n======== 나의 독서 기록장 ========");
        puts("1. 책 등록");
        puts("2. 내 책장 보기");
        puts("3. 제목·저자로 검색");
        puts("4. 책 상세 보기 및 편집");
        puts("5. 독서 현황");
        puts("6. 지금 저장");
        puts("0. 저장하고 종료");

        switch (askNumber("메뉴 선택: ", 0, 6)) {
            case 0:
                if (saveJournal()) {
                    return 0;
                }
                break;
            case 1:
                addBook();
                break;
            case 2:
                showBooks();
                break;
            case 3:
                searchBooks();
                break;
            case 4: {
                showBooks();
                if (bookCount > 0) {
                    int number = askNumber("책 번호 (0: 취소): ", 0, bookCount);
                    if (number > 0) {
                        openBook(number - 1);
                    }
                }
                break;
            }
            case 5:
                showStats();
                break;
            case 6:
                saveJournal();
                break;
        }
    }

    if (saveJournal()) {
        return 0;
    }
    return 1;
}
