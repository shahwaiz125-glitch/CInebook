#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_MOVIES 10
#define MAX_SHOWS 20
#define MAX_BOOKINGS 100
#define ROWS 4
#define COLS 5

typedef struct {
    int mov_id;
    char title[40];
    int duraton; // in mins
    char ratings[10];
    int active;
} Movie;

typedef struct { 
    int shw_id;
    int mov_id;
    int scrn_no;
    char time[15];
    float price;
    int seats[ROWS][COLS]; 
} Show;

typedef struct {
    char boking_id[20];
    int shw_id;
    char cust_name[40];
    int row;
    int coloum; 
    float amount;
    int status; // 1 = confirmed, 0 = cancelled
} Booking;

Movie movies[MAX_MOVIES];
Show shows[MAX_SHOWS];
Booking bookings[MAX_BOOKINGS];

int mov_cnt = 0;
int shw_cnt = 0;
int bok_cnt = 0;

// clears leftover newline from scanf
void clear_buffer() {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

// save everything to binary files
void save_data() {
    FILE *fm = fopen("movies.dat", "wb");
    if (fm != NULL) {
        fwrite(&mov_cnt, sizeof(int), 1, fm);
        fwrite(movies, sizeof(Movie), mov_cnt, fm);
        fclose(fm);
    }

    FILE *fs = fopen("shows.dat", "wb");
    if (fs != NULL) {
        fwrite(&shw_cnt, sizeof(int), 1, fs);
        fwrite(shows, sizeof(Show), shw_cnt, fs);
        fclose(fs);
    }

    FILE *fb = fopen("bookings.dat", "wb");
    if (fb != NULL) {
        fwrite(&bok_cnt, sizeof(int), 1, fb);
        fwrite(bookings, sizeof(Booking), bok_cnt, fb);
        fclose(fb);
    }
}

// hardcoded starter movies if no save file exists yet
void init_default_data() {
    movies[0].mov_id = 1;
    strcpy(movies[0].title, "Avengers Doomsday");
    movies[0].duraton = 169;
    strcpy(movies[0].ratings, "PG-13");
    movies[0].active = 1;

    movies[1].mov_id = 2;
    strcpy(movies[1].title, "Dune");
    movies[1].duraton = 148;
    strcpy(movies[1].ratings, "R-Rated");
    movies[1].active = 1;
    
    mov_cnt = 2;

    shows[0].shw_id = 101;
    shows[0].mov_id = 1;
    shows[0].scrn_no = 1;
    strcpy(shows[0].time, "6:00 PM");
    shows[0].price = 1200.0f;
    memset(shows[0].seats, 0, sizeof(shows[0].seats));

    shows[1].shw_id = 102;
    shows[1].mov_id = 1;
    shows[1].scrn_no = 2;
    strcpy(shows[1].time, "9:30 PM");
    shows[1].price = 1500.0f;
    memset(shows[1].seats, 0, sizeof(shows[1].seats));

    shows[2].shw_id = 103;
    shows[2].mov_id = 2;
    shows[2].scrn_no = 1;
    strcpy(shows[2].time, "7:00 PM");
    shows[2].price = 1000.0f;
    memset(shows[2].seats, 0, sizeof(shows[2].seats));

    shw_cnt = 3;
}

int find_show_index(int shwId) {
    for (int i = 0; i < shw_cnt; i++) {
        if (shows[i].shw_id == shwId){
            return i;
        }
    }
    return -1;
}

const char* get_movie_title(int movId) {
    for (int i = 0; i < mov_cnt; i++) {
        if (movies[i].mov_id == movId) return movies[i].title;
    }
    return "Unknown";
}

// load old data on startup
void load_data() {
    FILE *fm = fopen("movies.dat", "rb");
    if (fm != NULL) {
        fread(&mov_cnt, sizeof(int), 1, fm);
        fread(movies, sizeof(Movie), mov_cnt, fm);
        fclose(fm);
    }

    FILE *fs = fopen("shows.dat", "rb");
    if (fs != NULL) {
        fread(&shw_cnt, sizeof(int), 1, fs);
        fread(shows, sizeof(Show), shw_cnt, fs);
        fclose(fs);
    }

    FILE *fb = fopen("bookings.dat", "rb");
    if (fb != NULL) {
        fread(&bok_cnt, sizeof(int), 1, fb);
        fread(bookings, sizeof(Booking), bok_cnt, fb);
        fclose(fb);
    }

    if (mov_cnt == 0 && shw_cnt == 0) {
        init_default_data();
    }
}

void display_movies_and_shows() {
    int i, j;
    printf("\n--- MOVIES & SHOWTIMES ---\n");
    for (i = 0; i < mov_cnt; i++) {
        if (!movies[i].active) continue;
        printf("[%d] %s (%d mins, %s)\n",
               movies[i].mov_id, movies[i].title, movies[i].duraton, movies[i].ratings);
        for (j = 0; j < shw_cnt; j++) {
            if (shows[j].mov_id == movies[i].mov_id) {
                printf("    Show ID: %d | Screen %d | %s | Rs. %.2f\n",
                       shows[j].shw_id, shows[j].scrn_no, shows[j].time, shows[j].price);
            }
        }
    }
}

// prints 2d seat grid
void display_seat_map(const Show *s) {
    int c, r;
    printf("\n======= SCREEN %d (%s) =======\n", s->scrn_no, s->time);
    printf("     ");
    for (c = 0; c < COLS; c++) printf(" %d  ", c + 1);
    printf("\n");
    for (r = 0; r < ROWS; r++) {
        printf("  %c  ", 'A' + r);
        for (c = 0; c < COLS; c++) {
            printf("%s ", s->seats[r][c] ? "[X]" : "[0]"); 
        }
        printf("\n");
    }
    printf("[0] Available   [X] Booked\n"); 
}

void search_booking() {
    char trgt_id[20];
    int i;
    printf("Enter Booking ID (e.g., CB-1001): ");
    scanf("%19s", trgt_id);

    for (i = 0; i < bok_cnt; i++) {
        if (strcmp(bookings[i].boking_id, trgt_id) == 0) {
            printf("\nID: %s | Customer: %s | Show: %d | Seat: %c%d | Rs. %.2f | Status: %s\n",
                   bookings[i].boking_id, bookings[i].cust_name, bookings[i].shw_id,
                   'A' + bookings[i].row, bookings[i].coloum + 1, bookings[i].amount,
                   bookings[i].status ? "Confirmed" : "Cancelled");
            return;
        }
    }
    printf("No booking found with ID %s.\n", trgt_id);
}

void cancel_booking() {
    char trgt_id[20];
    int i, sIdx;
    printf("Enter Booking ID to cancel: ");
    scanf("%19s", trgt_id);

    for (i = 0; i < bok_cnt; i++) {
        if (strcmp(bookings[i].boking_id, trgt_id) == 0) {
            if (bookings[i].status == 0) {
                printf("Booking %s is already cancelled.\n", trgt_id);
                return;
            }
            // free up the seat again
            sIdx = find_show_index(bookings[i].shw_id);
            if (sIdx != -1) {
                shows[sIdx].seats[bookings[i].row][bookings[i].coloum] = 0;
            }
            bookings[i].status = 0;
            save_data();
            printf("Booking %s cancelled and seat %c%d released.\n",
                   trgt_id, 'A' + bookings[i].row, bookings[i].coloum + 1);
            return;
        }
    }
    printf("Booking ID %s not found.\n", trgt_id);
}

void book_ticket() {
    int shw_id, idx, col_num, r, c, confrm;
    char row_char;
    char cname[40];
    Booking b;

    if (bok_cnt >= MAX_BOOKINGS) {
        printf("Booking capacity reached!\n");
        return;
    }

    display_movies_and_shows();
    printf("Enter Show ID: ");
    if (scanf("%d", &shw_id) != 1) {
        clear_buffer();
        printf("Invalid input!\n");
        return;
    }

    idx = find_show_index(shw_id);
    if (idx == -1) {
        printf("Show ID not found!\n");
        return;
    }

    display_seat_map(&shows[idx]);

    printf("Enter Seat Row (A-%c) and Column (1-%d): ", 'A' + ROWS - 1, COLS);
    if (scanf(" %c %d", &row_char, &col_num) != 2) {
        clear_buffer();
        printf("Invalid seat input!\n");
        return;
    }

    // make uppercase if user typed lowercase
    if (row_char >= 'a' && row_char <= 'z') row_char = row_char - 32;
    r = row_char - 'A';
    c = col_num - 1;

    if (r < 0 || r >= ROWS || c < 0 || c >= COLS) {
        printf("Seat out of valid range!\n");
        return;
    }
    if (shows[idx].seats[r][c] == 1) {
        printf("Seat %c%d is already booked!\n", row_char, col_num);
        return;
    }

    clear_buffer();
    printf("Enter Customer Name: ");
    if (!fgets(cname, sizeof(cname), stdin)) return;
    cname[strcspn(cname, "\n")] = '\0';
    if (strlen(cname) == 0) strcpy(cname, "Guest");

    printf("Total Payable: Rs. %.2f. Confirm booking? (1 = Yes, 0 = No): ", shows[idx].price);
    if (scanf("%d", &confrm) != 1 || confrm != 1) {
        clear_buffer();
        printf("Booking cancelled before confirmation.\n");
        return;
    }

    // lock seat and save ticket
    shows[idx].seats[r][c] = 1;
    
    sprintf(b.boking_id, "CB-%d", 1001 + bok_cnt);
    b.shw_id = shw_id;
    strcpy(b.cust_name, cname);
    b.row = r;
    b.coloum = c;
    b.amount = shows[idx].price;
    b.status = 1;
    bookings[bok_cnt++] = b;

    save_data();
    printf("\nBooking Confirmed! Ticket ID: %s | Seat: %c%d | Total: Rs. %.2f\n",
           b.boking_id, row_char, col_num, b.amount);
}

void add_movie() {
    Movie m;
    if (mov_cnt >= MAX_MOVIES) {
        printf("Movie limit reached.\n");
        return;
    }
    clear_buffer();
    
    m.mov_id = mov_cnt + 1;
    printf("Movie Title: ");
    fgets(m.title, sizeof(m.title), stdin);
    m.title[strcspn(m.title, "\n")] = '\0';
    printf("Duration (minutes): ");
    scanf("%d", &m.duraton);
    printf("Rating: ");
    scanf("%9s", m.ratings);
    m.active = 1;
    movies[mov_cnt++] = m;
    save_data();
    printf("Added movie #%d: %s\n", m.mov_id, m.title);
}

void add_show() {
    Show s;
    int i;
    memset(&s, 0, sizeof(Show));

    if (shw_cnt >= MAX_SHOWS || mov_cnt == 0) {
        printf("Cannot add show (limit reached or no movies).\n");
        return;
    }
    
    s.shw_id = 101 + shw_cnt;
    for (i = 0; i < mov_cnt; i++) {
        if (movies[i].active) printf("Movie ID %d: %s\n", movies[i].mov_id, movies[i].title);
    }
    printf("Select Movie ID: ");
    scanf("%d", &s.mov_id);
    printf("Screen Number: ");
    scanf("%d", &s.scrn_no);
    printf("Showtime (e.g., 8:30PM): ");
    scanf("%14s", s.time);
    printf("Ticket Price: ");
    scanf("%f", &s.price);

    shows[shw_cnt++] = s;
    save_data();
    printf("Created Show ID %d.\n", s.shw_id);
}

// calculate occupancy % and total cash earned
void view_reports() {
    int tot_seats = shw_cnt * ROWS * COLS;
    int boked_all = 0;
    float tot_rev = 0.0f;
    int conf_tix = 0;
    int i, r, c;
    float occ, ovrall_occ;

    printf("\n--- ADMIN OCCUPANCY & REVENUE REPORT ---\n");

    for (i = 0; i < shw_cnt; i++) {
        int booked_in_show = 0;
        for (r = 0; r < ROWS; r++) {
            for (c = 0; c < COLS; c++) {
                if (shows[i].seats[r][c] == 1) booked_in_show++;
            }
        }
        boked_all += booked_in_show;
        occ = (ROWS * COLS > 0) ? (booked_in_show * 100.0f) / (ROWS * COLS) : 0.0f;
        printf("Show %d (%s - %s): %d/%d seats (%.1f%%) | Rs. %.2f\n",
               shows[i].shw_id, get_movie_title(shows[i].mov_id), shows[i].time,
               booked_in_show, ROWS * COLS, occ, shows[i].price);
    }

    for (i = 0; i < bok_cnt; i++) {
        if (bookings[i].status == 1) {
            tot_rev += bookings[i].amount;
            conf_tix++;
        }
    }

    ovrall_occ = (tot_seats > 0) ? (boked_all * 100.0f) / tot_seats : 0.0f;
    printf("----------------------------------------\n");
    printf("Confirmed Tickets: %d | Overall Occupancy: %.1f%% | Total Revenue: Rs. %.2f\n",
           conf_tix, ovrall_occ, tot_rev);
}

void customer_portal() {
    int choice;
    do {
        printf("\n--- CUSTOMER PORTAL ---\n");
        printf("1. View Movies & Showtimes\n2. Book Ticket\n3. Search Booking\n4. Cancel Booking\n5. Back\nChoice: ");
        if (scanf("%d", &choice) != 1) {
            clear_buffer();
            continue;
        }
        if (choice == 1) {
            display_movies_and_shows();
        } else if (choice == 2) {
            book_ticket();
        } else if (choice == 3) {
            search_booking();
        } else if (choice == 4) {
            cancel_booking();
        } else if (choice == 5) {
            // go back to main menu
        } else {
            printf("Invalid option.\n");
        }
    } while (choice != 5);
}

void admin_portal() {
    int choice;
    do {
        printf("\n--- ADMIN PORTAL ---\n");
        printf("1. Add Movie\n2. Add Showtime\n3. View Reports\n4. Back\nChoice: ");
        if (scanf("%d", &choice) != 1) {
            clear_buffer();
            continue;
        }
        if(choice == 1) add_movie();
        else if(choice == 2) add_show();
        else if(choice == 3) view_reports();
        else if(choice == 4) {}
        else printf("Invalid option.\n");
    } while (choice != 4);
}

int main() {
    int choice;
    load_data();
    do {
        printf("\n=== CINEBOOK SYSTEM ===\n");
        printf("1. Customer Portal\n2. Administrator Portal\n3. Exit\nChoice: ");
        if (scanf("%d", &choice) != 1) {
            clear_buffer();
            continue;
        }
        if (choice == 1) {
            customer_portal();
        } else if (choice == 2) {
            admin_portal();
        } else if (choice == 3) {
            save_data();
            printf("Saved and exited.\n");
        } else {
            printf("Invalid choice.\n");
        }
    } while (choice != 3);
}