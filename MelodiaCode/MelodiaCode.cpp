#include <iostream>
#include <string>
#include <iomanip>
#include <cstdlib>
#include <ctime>

using namespace std;

typedef struct Musica {
    string titulo;
    string artista;
    int duracao;
    Musica* prox;
    Musica* ant;
} Musica;

typedef struct ListaDupla {
    Musica* inicio;
    Musica* fim;
    Musica* atual;
    int tamanho;
} ListaDupla;

typedef struct NoMusica {
    Musica* musica;
    NoMusica* prox;
} NoMusica;

typedef struct Pilha {
    NoMusica* topo;
    int tamanho;
} Pilha;

typedef struct Fila {
    NoMusica* frente;
    NoMusica* tras;
    int tamanho;
} Fila;

Musica* criarMusica(string titulo, string artista, int duracao) {
    Musica* m = new Musica;

    m->titulo = titulo;
    m->artista = artista;
    m->duracao = duracao;
    m->prox = nullptr;
    m->ant = nullptr;

    return m;
}

void inicializarLista(ListaDupla& lista) {
    lista.inicio = lista.fim = lista.atual = nullptr;
    lista.tamanho = 0;
}

void inicializarPilha(Pilha& p) {
    p.topo = nullptr;
    p.tamanho = 0;
}

void inicializarFila(Fila& f) {
    f.frente = f.tras = nullptr;
    f.tamanho = 0;
}

// Lista duplamente encadeada
void inserirFimLista(ListaDupla& lista, Musica* nova) {
    if (lista.fim == nullptr) {
        lista.inicio = lista.fim = nova;
    }
    else {
        lista.fim->prox = nova;
        nova->ant = lista.fim;
        lista.fim = nova;
    }
    lista.tamanho++;

    if (lista.atual == nullptr) lista.atual = nova;
}

void exibirBiblioteca(const ListaDupla& lista) {
    if (lista.inicio == nullptr) {
        cout << "Biblioteca vazia!\n";

        return;
    }
    cout << "=== BIBLIOTECA DE MUSICAS (" << lista.tamanho << ") ===\n";
    Musica* aux = lista.inicio;

    int i = 1;
    while (aux != nullptr) {
        cout << i++ << ". " << aux->titulo << " - " << aux->artista
            << " (" << aux->duracao / 60 << ":" << setw(2) << setfill('0') << aux->duracao % 60 << ")\n";
        aux = aux->prox;
    }
    cout << setfill(' ');
}

Musica* buscarMusicaLista(const ListaDupla& lista, string titulo) {
    Musica* aux = lista.inicio;

    while (aux != nullptr) {
        if (aux->titulo == titulo) return aux;
        aux = aux->prox;
    }
    return nullptr;
}

void removerMusicaLista(ListaDupla& lista, string titulo) {
    Musica* m = buscarMusicaLista(lista, titulo);

    if (!m) {
        cout << "Musica nao encontrada!\n";

        return;
    }

    if (m->ant) m->ant->prox = m->prox;
    else lista.inicio = m->prox;

    if (m->prox) m->prox->ant = m->ant;
    else lista.fim = m->prox;

    if (lista.atual == m) {
        lista.atual = m->prox ? m->prox : m->ant;
    }
    delete m;
    lista.tamanho--;

    cout << "Musica removida com sucesso!\n";
}

// Pilha
void push(Pilha& p, Musica* m) {
    NoMusica* novo = new NoMusica;

    novo->musica = m;
    novo->prox = p.topo;

    p.topo = novo;
    p.tamanho++;
}

Musica* pop(Pilha& p) {
    if (p.topo == nullptr) return nullptr;

    NoMusica* removido = p.topo;
    Musica* m = removido->musica;

    p.topo = p.topo->prox;
    delete removido;
    p.tamanho--;

    return m;
}

void exibirHistorico(const Pilha& p) {
    if (p.tamanho == 0) {
        cout << "Historico vazio!\n";

        return;
    }
    cout << "=== HISTORICO DE REPRODUCAO (" << p.tamanho << ") ===\n";
    NoMusica* aux = p.topo;

    int i = 1;
    while (aux != nullptr) {
        cout << i++ << ". " << aux->musica->titulo << " - " << aux->musica->artista << endl;
        aux = aux->prox;
    }
}

// Fila
void enqueue(Fila& f, Musica* m) {
    NoMusica* novo = new NoMusica;

    novo->musica = m;
    novo->prox = nullptr;

    if (f.tras == nullptr) {
        f.frente = f.tras = novo;
    }
    else {
        f.tras->prox = novo;
        f.tras = novo;
    }
    f.tamanho++;
}

Musica* dequeue(Fila& f) {
    if (f.frente == nullptr) return nullptr;

    NoMusica* removido = f.frente;
    Musica* m = removido->musica;

    f.frente = f.frente->prox;

    if (f.frente == nullptr) f.tras = nullptr;
    delete removido;
    f.tamanho--;

    return m;
}

void exibirFilaReproducao(const Fila& f) {
    if (f.tamanho == 0) {
        cout << "Fila de reproducao vazia!\n";

        return;
    }
    cout << "=== PROXIMAS NA FILA (" << f.tamanho << ") ===\n";
    NoMusica* aux = f.frente;

    int i = 1;
    while (aux != nullptr) {
        cout << i++ << ". " << aux->musica->titulo << " - " << aux->musica->artista << endl;
        aux = aux->prox;
    }
}

void reproduzirMusica(ListaDupla& playlist, Pilha& historico, Fila& filaProximas) {
    if (playlist.atual == nullptr) {
        cout << "Nenhuma musica na playlist atual!\n";

        return;
    }
    push(historico, playlist.atual);

    cout << "\nReproduzindo agora:\n";
    cout << "   " << playlist.atual->titulo << " - " << playlist.atual->artista << endl;
    cout << "   Duracao: " << playlist.atual->duracao / 60 << ":"
        << setw(2) << setfill('0') << playlist.atual->duracao % 60 << "\n\n";

    if (filaProximas.tamanho > 0) {
        Musica* proxima = dequeue(filaProximas);

        playlist.atual = proxima;
    }
    else if (playlist.atual->prox != nullptr) {
        playlist.atual = playlist.atual->prox;
    }
}

void proximaMusica(ListaDupla& playlist) {
    if (playlist.atual && playlist.atual->prox) {
        playlist.atual = playlist.atual->prox;
        cout << "Avancou para: " << playlist.atual->titulo << " - " << playlist.atual->artista << endl;
    }
    else {
        cout << "Ja esta na ultima musica!\n";
    }
}

void musicaAnterior(ListaDupla& playlist) {
    if (playlist.atual && playlist.atual->ant) {
        playlist.atual = playlist.atual->ant;
        cout << "Voltou para: " << playlist.atual->titulo << " - " << playlist.atual->artista << endl;
    }
    else {
        cout << "Ja esta na primeira musica!\n";
    }
}

void voltarHistorico(ListaDupla& playlist, Pilha& historico) {
    Musica* ultima = pop(historico);

    if (ultima) {
        playlist.atual = ultima;
        cout << "Voltou no historico para: " << ultima->titulo << " - " << ultima->artista << endl;
    }
    else {
        cout << "Historico vazio!\n";
    }
}

int main() {
    srand(time(NULL));
    setlocale(LC_ALL, "");

    ListaDupla biblioteca;
    ListaDupla playlistAtual;
    Pilha historico;
    Fila filaProximas;

    inicializarLista(biblioteca);
    inicializarLista(playlistAtual);
    inicializarPilha(historico);
    inicializarFila(filaProximas);

    // Músicas pré-cadastradas
    inserirFimLista(biblioteca, criarMusica("Bohemian Rhapsody", "Queen", 355));
    inserirFimLista(biblioteca, criarMusica("Billie Jean", "Michael Jackson", 294));
    inserirFimLista(biblioteca, criarMusica("Smells Like Teen Spirit", "Nirvana", 301));
    inserirFimLista(biblioteca, criarMusica("Lose Yourself", "Eminem", 326));
    inserirFimLista(biblioteca, criarMusica("Shape of You", "Ed Sheeran", 233));

    while (true) {
        cout << "\n============= MELODIA CODE - MUSIC PLAYER =============\n";
        cout << "| 0 | Sair                                            |\n";
        cout << "| 1 | Cadastrar nova musica na biblioteca             |\n";
        cout << "| 2 | Listar biblioteca                               |\n";
        cout << "| 3 | Buscar musica                                   |\n";
        cout << "| 4 | Remover musica da biblioteca                    |\n";
        cout << "| 5 | Adicionar musica a playlist atual               |\n";
        cout << "| 6 | Reproduzir (iniciar/tocar proxima)              |\n";
        cout << "| 7 | Proxima musica                                  |\n";
        cout << "| 8 | Musica anterior                                 |\n";
        cout << "| 9 | Adicionar a fila de reproducao                  |\n";
        cout << "| 10 | Exibir fila de reproducao                      |\n";
        cout << "| 11 | Exibir historico de reproducao                 |\n";
        cout << "| 12 | Voltar a ultima musica do historico            |\n";
        cout << "| 13 | Exibir playlist atual                          |\n";
        cout << "=======================================================\n";

        int option;

        cout << "Opcao: ";
        cin >> option;
        cin.ignore();

        if (option == 0)
            break;

        string titulo, artista;
        int duracao;

        if (option == 1) {
            cout << "Titulo: ";
            getline(cin, titulo);

            cout << "Artista: ";
            getline(cin, artista);

            cout << "Duracao (segundos): ";
            cin >> duracao;

            inserirFimLista(biblioteca, criarMusica(titulo, artista, duracao));
            cout << "Musica cadastrada com sucesso!\n";
        }
        else if (option == 2) {
            exibirBiblioteca(biblioteca);
        }
        else if (option == 3) {
            cout << "Buscar por titulo: ";
            getline(cin, titulo);

            Musica* encontrada = buscarMusicaLista(biblioteca, titulo);

            if (encontrada) {
                cout << "Encontrada: " << encontrada->titulo << " - " << encontrada->artista << endl;
            }
            else {
                cout << "Musica nao encontrada.\n";
            }
        }
        else if (option == 4) {
            cout << "Titulo para remover: ";
            getline(cin, titulo);

            removerMusicaLista(biblioteca, titulo);
        }
        else if (option == 5) {
            cout << "Titulo da musica para adicionar a playlist: ";
            getline(cin, titulo);

            Musica* m = buscarMusicaLista(biblioteca, titulo);

            if (m) {
                inserirFimLista(playlistAtual, m);
                cout << "Adicionada a playlist atual!\n";
            }
            else {
                cout << "Musica nao encontrada na biblioteca.\n";
            }
        }
        else if (option == 6) {
            reproduzirMusica(playlistAtual, historico, filaProximas);
        }
        else if (option == 7) {
            proximaMusica(playlistAtual);
        }
        else if (option == 8) {
            musicaAnterior(playlistAtual);
        }
        else if (option == 9) {
            cout << "Titulo para fila de reproducao: ";
            getline(cin, titulo);

            Musica* m = buscarMusicaLista(biblioteca, titulo);

            if (m) {
                enqueue(filaProximas, m);
                cout << "Adicionada a fila!\n";
            }
        }
        else if (option == 10) {
            exibirFilaReproducao(filaProximas);
        }
        else if (option == 11) {
            exibirHistorico(historico);
        }
        else if (option == 12) {
            voltarHistorico(playlistAtual, historico);
        }
        else if (option == 13) {
            cout << "\n=== PLAYLIST ATUAL ===\n";
            if (playlistAtual.atual)
                cout << "Reproduzindo " << playlistAtual.atual->titulo << " - " << playlistAtual.atual->artista << " (reproduzindo)\n";

            exibirBiblioteca(playlistAtual);
        }
        else {
            cout << "Opcao invalida!\n";
        }
    }

    cout << "Obrigado por usar o MelodiaCode Player!\n";
    return 0;
}