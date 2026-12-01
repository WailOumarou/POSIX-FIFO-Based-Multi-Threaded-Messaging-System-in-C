#include <pthread.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#define FIFO_AB "/tmp/fifo_ab"
#define FIFO_BA "/tmp/fifo_ba"
#define MAX_LEN 256

// Fixed-size message (< PIPE_BUF) guarantees atomic FIFO/pipe reads and writes
typedef struct {
    char type;           // 'M': incoming, 'O': outgoing, 'S': stats, 'Q': quit
    char text[MAX_LEN];
} Msg;

static char me, peer;
static int rd_fd, wr_fd, disp_pipe[2];
static int sent_cnt = 0, recv_cnt = 0;
static pthread_mutex_t mtx = PTHREAD_MUTEX_INITIALIZER;

// 1. Console Input Thread: reads user lines and forwards to comm/display threads
void *input_thread(void *arg) {
    (void)arg;
    Msg m;
    while (1) {
        printf("%c> ", me);
        fflush(stdout);
        if (!fgets(m.text, MAX_LEN, stdin)) strcpy(m.text, "/quit");
        m.text[strcspn(m.text, "\n")] = '\0';

        if (strcmp(m.text, "/quit") == 0) {
            m.type = 'Q';
            write(rd_fd, &m, sizeof(m));        // Wake & stop comm_thread
            write(disp_pipe[1], &m, sizeof(m)); // Stop display_thread
            break;
        } else if (strcmp(m.text, "/stats") == 0) {
            m.type = 'S';
            write(disp_pipe[1], &m, sizeof(m));
        } else if (m.text[0] != '\0') {
            m.type = 'O';                       // Route outgoing msg to comm_thread
            write(rd_fd, &m, sizeof(m));
        }
    }
    return NULL;
}

// 2. Communication Thread: writes outgoing FIFO and reads incoming FIFO
void *comm_thread(void *arg) {
    (void)arg;
    Msg m;
    while (read(rd_fd, &m, sizeof(m)) > 0) {
        if (m.type == 'Q') break;

        if (m.type == 'O') {                    // Outgoing message from input_thread
            m.type = 'M';
            if (write(wr_fd, &m, sizeof(m)) > 0) {
                pthread_mutex_lock(&mtx);
                sent_cnt++;
                pthread_mutex_unlock(&mtx);
            }
        } else if (m.type == 'M') {             // Incoming message from peer
            pthread_mutex_lock(&mtx);
            recv_cnt++;
            pthread_mutex_unlock(&mtx);
            write(disp_pipe[1], &m, sizeof(m));
        }
    }
    return NULL;
}

// 3. Display Thread: prints incoming messages and /stats output
void *display_thread(void *arg) {
    (void)arg;
    Msg m;
    while (read(disp_pipe[0], &m, sizeof(m)) > 0) {
        if (m.type == 'Q') break;
        if (m.type == 'S') {
            pthread_mutex_lock(&mtx);
            printf("\rGönderilen = %d Alınan = %d\n%c> ", sent_cnt, recv_cnt, me);
            pthread_mutex_unlock(&mtx);
        } else if (m.type == 'M') {
            printf("\r[%c] %s\n%c> ", peer, m.text, me);
        }
        fflush(stdout);
    }
    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc != 2 || (argv[1][0] != 'A' && argv[1][0] != 'B') || argv[1][1] != '\0') {
        fprintf(stderr, "Kullanım: %s <A|B>\n", argv[0]);
        return 1;
    }

    signal(SIGPIPE, SIG_IGN);
    me = argv[1][0];
    peer = (me == 'A') ? 'B' : 'A';

    // Create FIFOs (ignore if they already exist)
    mkfifo(FIFO_AB, 0666);
    mkfifo(FIFO_BA, 0666);

    // Open in "r+" (O_RDWR) mode to avoid blocking on startup or premature EOF
    FILE *wr_fp = fopen(me == 'A' ? FIFO_AB : FIFO_BA, "r+");
    FILE *rd_fp = fopen(me == 'A' ? FIFO_BA : FIFO_AB, "r+");
    if (!wr_fp || !rd_fp || pipe(disp_pipe) != 0) {
        perror("FIFO/pipe acilamadi");
        return 1;
    }
    wr_fd = fileno(wr_fp);
    rd_fd = fileno(rd_fp);

    pthread_t t_in, t_comm, t_disp;
    pthread_create(&t_in,   NULL, input_thread,   NULL);
    pthread_create(&t_comm, NULL, comm_thread,    NULL);
    pthread_create(&t_disp, NULL, display_thread, NULL);

    pthread_join(t_in,   NULL);
    pthread_join(t_comm, NULL);
    pthread_join(t_disp, NULL);

    fclose(rd_fp);
    fclose(wr_fp);
    close(disp_pipe[0]);
    close(disp_pipe[1]);
    return 0;
}