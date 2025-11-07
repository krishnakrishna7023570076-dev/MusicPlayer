#include <stdio.h>
#include <stdlib.h>

// Structure for song node
struct Song {
    char title[50];
    char artist[50];
    struct Song *next;
};

struct Song *head = NULL;

// Function to manually copy string (no strcpy)
void copyString(char dest[], char src[]) {
    int i = 0;
    while (src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

// Function to compare two strings (no strcmp)
int compareString(char a[], char b[]) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i])
            return 0; // not equal
        i++;
    }
    if (a[i] == '\0' && b[i] == '\0')
        return 1; // equal
    else
        return 0;
}

// Function to create a new song node
struct Song* createSong(char title[], char artist[]) {
    struct Song *newSong = (struct Song*)malloc(sizeof(struct Song));
    copyString(newSong->title, title);
    copyString(newSong->artist, artist);
    newSong->next = NULL;
    return newSong;
}

// Add song at end
void addSong(char title[], char artist[]) {
    struct Song *newSong = createSong(title, artist);

    if (head == NULL) {
        head = newSong;
        printf("Song added as first song.\n");
        return;
    }

    struct Song *temp = head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = newSong;
    printf("Song added to playlist.\n");
}

// Delete song by title
void deleteSong(char title[]) {
    struct Song *temp = head, *prev = NULL;

    if (temp != NULL && compareString(temp->title, title)) {
        head = temp->next;
        free(temp);
        printf("Song deleted successfully.\n");
        return;
    }

    while (temp != NULL && !compareString(temp->title, title)) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Song not found.\n");
        return;
    }

    prev->next = temp->next;
    free(temp);
    printf("Song deleted successfully.\n");
}

// Display all songs
void displayPlaylist() {
    if (head == NULL) {
        printf("Playlist is empty.\n");
        return;
    }

    struct Song *temp = head;
    printf("\n--- Playlist ---\n");
    while (temp != NULL) {
        printf("Title: %s | Artist: %s\n", temp->title, temp->artist);
        temp = temp->next;
    }
}

// Play songs
void playSongs() {
    if (head == NULL) {
        printf("Playlist is empty. Add songs first.\n");
        return;
    }

    struct Song *temp = head;
    while (temp != NULL) {
        printf("Now Playing: %s by %s\n", temp->title, temp->artist);
        temp = temp->next;
    }
}

// Main menu
int main() {
    int choice;
    char title[50], artist[50];

    while (1) {
        printf("\n=== MUSIC PLAYER MENU ===\n");
        printf("1. Add Song\n");
        printf("2. Delete Song\n");
        printf("3. Display Playlist\n");
        printf("4. Play Songs\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // clear newline

        if (choice == 1) {
            printf("Enter song title: ");
            gets(title); // for simplicity; use fgets in real applications
            printf("Enter artist name: ");
            gets(artist);
            addSong(title, artist);
        }
        else if (choice == 2) {
            printf("Enter song title to delete: ");
            gets(title);
            deleteSong(title);
        }
        else if (choice == 3) {
            displayPlaylist();
        }
        else if (choice == 4) {
            playSongs();
        }
        else if (choice == 5) {
            printf("Exiting Music Player. Goodbye!\n");
            exit(0);
        }
        else {
            printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}

