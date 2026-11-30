#include <stdio.h>
#include <string.h>

#define MAX_BOOKS 100

typedef struct {
    int id;
    char title[100];
    char author[50];
    int available;
} Book;

Book books[MAX_BOOKS];
int bookCount = 0;
int nextId = 1;

int readLine(char text[], int size) {
    if (fgets(text, size, stdin) == NULL) {
        return 0;
    }

    int length = strlen(text);

    if (length > 0 && text[length - 1] == '\n') {
        text[length - 1] = '\0';
        return 1;
    }

    int ch = getchar();

    if (ch == '\n' || ch == EOF) {
        return 1;
    }

    while (ch != '\n' && ch != EOF) {
        ch = getchar();
    }

    return 0;
}

int readNumber(int *number) {
    char line[32];
    char extra;

    if (!readLine(line, sizeof(line))) {
        return 0;
    }

    return sscanf(line, "%9d %c", number, &extra) == 1;
}

int readText(char text[], int size) {
    if (!readLine(text, size)) {
        printf("입력이 너무 길거나 끝났습니다.\n");
        return 0;
    }

    if (text[strspn(text, " \t")] == '\0') {
        printf("내용을 입력해 주세요.\n");
        return 0;
    }

    return 1;
}

int findBookIndex(int id) {
    for (int i = 0; i < bookCount; i++) {
        if (books[i].id == id) {
            return i;
        }
    }

    return -1;
}

void printBook(Book book) {
    printf("\n도서 번호: %d\n", book.id);
    printf("도서명: %s\n", book.title);
    printf("저자: %s\n", book.author);
    printf("대출 상태: %s\n", book.available ? "대출 가능" : "대출 중");
}

int selectBook(const char prompt[]) {
    int id;

    printf("%s", prompt);

    if (!readNumber(&id)) {
        printf("도서 번호를 숫자로 입력해 주세요.\n");
        return -1;
    }

    int index = findBookIndex(id);

    if (index == -1) {
        printf("해당 도서를 찾을 수 없습니다.\n");
    }

    return index;
}

// 도서 등록
void addBook(void) {
    if (bookCount >= MAX_BOOKS) {
        printf("더 이상 도서를 등록할 수 없습니다.\n");
        return;
    }

    Book newBook;

    printf("\n[도서 등록]\n");
    printf("도서명: ");

    if (!readText(newBook.title, sizeof(newBook.title))) {
        return;
    }

    printf("저자: ");

    if (!readText(newBook.author, sizeof(newBook.author))) {
        return;
    }

    newBook.id = nextId++;
    newBook.available = 1;
    books[bookCount] = newBook;
    bookCount++;

    printf("도서가 등록되었습니다.\n");
}

// 전체 도서 조회
void showBooks(void) {
    printf("\n[전체 도서 목록]\n");

    if (bookCount == 0) {
        printf("등록된 도서가 없습니다.\n");
        return;
    }

    for (int i = 0; i < bookCount; i++) {
        printBook(books[i]);
    }
}

// 도서 검색
void searchBook(void) {
    char search[100];
    int found = 0;

    printf("\n[도서 검색]\n");
    printf("검색할 도서명: ");

    if (!readText(search, sizeof(search))) {
        return;
    }

    for (int i = 0; i < bookCount; i++) {
        if (strstr(books[i].title, search) != NULL) {
            printBook(books[i]);
            found = 1;
        }
    }

    if (!found) {
        printf("검색 결과가 없습니다.\n");
    }
}

// 도서 정보 수정
void updateBook(void) {
    printf("\n[도서 정보 수정]\n");

    int index = selectBook("수정할 도서 번호: ");

    if (index == -1) {
        return;
    }

    Book editedBook = books[index];

    printf("새로운 도서명: ");

    if (!readText(editedBook.title, sizeof(editedBook.title))) {
        return;
    }

    printf("새로운 저자: ");

    if (!readText(editedBook.author, sizeof(editedBook.author))) {
        return;
    }

    books[index] = editedBook;
    printf("도서 정보가 수정되었습니다.\n");
}

// 도서 삭제
void deleteBook(void) {
    printf("\n[도서 삭제]\n");

    int index = selectBook("삭제할 도서 번호: ");

    if (index == -1) {
        return;
    }

    for (int i = index; i < bookCount - 1; i++) {
        books[i] = books[i + 1];
    }

    bookCount--;
    printf("도서가 삭제되었습니다.\n");
}

// 도서 대출
void borrowBook(void) {
    printf("\n[도서 대출]\n");

    int index = selectBook("대출할 도서 번호: ");

    if (index == -1) {
        return;
    }

    if (books[index].available == 1) {
        books[index].available = 0;
        printf("도서 대출이 완료되었습니다.\n");
    } else {
        printf("이미 대출 중인 도서입니다.\n");
    }
}

// 도서 반납
void returnBook(void) {
    printf("\n[도서 반납]\n");

    int index = selectBook("반납할 도서 번호: ");

    if (index == -1) {
        return;
    }

    if (books[index].available == 0) {
        books[index].available = 1;
        printf("도서 반납이 완료되었습니다.\n");
    } else {
        printf("이미 반납된 도서입니다.\n");
    }
}

int main(void) {
    int menu;

    while (1) {
        printf("\n============================\n");
        printf("       도서 관리 프로그램\n");
        printf("============================\n");
        printf("1. 도서 등록\n");
        printf("2. 전체 도서 조회\n");
        printf("3. 도서 검색\n");
        printf("4. 도서 정보 수정\n");
        printf("5. 도서 삭제\n");
        printf("6. 도서 대출\n");
        printf("7. 도서 반납\n");
        printf("0. 프로그램 종료\n");
        printf("============================\n");
        printf("메뉴 선택: ");

        if (!readNumber(&menu)) {
            if (feof(stdin) || ferror(stdin)) {
                return 0;
            }

            printf("메뉴 번호를 숫자로 입력해 주세요.\n");
            continue;
        }

        switch (menu) {
            case 1:
                addBook();
                break;
            case 2:
                showBooks();
                break;
            case 3:
                searchBook();
                break;
            case 4:
                updateBook();
                break;
            case 5:
                deleteBook();
                break;
            case 6:
                borrowBook();
                break;
            case 7:
                returnBook();
                break;
            case 0:
                printf("프로그램을 종료합니다.\n");
                return 0;
            default:
                printf("잘못된 메뉴입니다.\n");
        }
    }
}
