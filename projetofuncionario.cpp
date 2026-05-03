#include <iostream>
#include <string>
#include <iomanip>
#include <cctype>

using namespace std;

struct Funcionario {
    string prontuario;
    string nome;
    double salario;
};

struct No {
    Funcionario funcionario;
    No* proximo;
};

string trim(const string& texto) {
    size_t inicio = texto.find_first_not_of(" \t\n\r");

    if (inicio == string::npos) {
        return "";
    }

    size_t fim = texto.find_last_not_of(" \t\n\r");
    return texto.substr(inicio, fim - inicio + 1);
}

string normalizarProntuario(string prontuario) {
    prontuario = trim(prontuario);

    for (char& c : prontuario) {
        c = toupper(static_cast<unsigned char>(c));
    }

    return prontuario;
}

bool prontuarioValido(const string& prontuario) {
    if (prontuario.length() != 9) {
        return false;
    }

    if (!isalpha(prontuario[0]) || !isalpha(prontuario[1])) {
        return false;
    }

    for (int i = 2; i < 9; i++) {
        if (!isdigit(prontuario[i])) {
            return false;
        }
    }

    return true;
}

No* pesquisarFuncionario(No* lista, const string& prontuario) {
    No* atual = lista;

    while (atual != nullptr) {
        if (atual->funcionario.prontuario == prontuario) {
            return atual;
        }

        atual = atual->proximo;
    }

    return nullptr;
}

int lerOpcao() {
    string entrada;
    int opcao;

    while (true) {
        cout << "Escolha uma opcao: ";
        getline(cin, entrada);

        try {
            size_t pos;
            opcao = stoi(entrada, &pos);

            if (pos == entrada.length()) {
                return opcao;
            }
        } catch (...) {
        }

        cout << "Opcao invalida. Digite um numero.\n";
    }
}

double lerSalario() {
    string entrada;
    double salario;

    while (true) {
        cout << "Salario: ";
        getline(cin, entrada);

        for (char& c : entrada) {
            if (c == ',') {
                c = '.';
            }
        }

        try {
            size_t pos;
            salario = stod(entrada, &pos);

            if (pos == entrada.length() && salario >= 0) {
                return salario;
            }
        } catch (...) {
        }

        cout << "Salario invalido. Digite um valor numerico maior ou igual a zero.\n";
    }
}

string lerProntuario() {
    string prontuario;

    while (true) {
        cout << "Prontuario no formato LLNNNNNNN: ";
        getline(cin, prontuario);

        prontuario = normalizarProntuario(prontuario);

        if (prontuarioValido(prontuario)) {
            return prontuario;
        }

        cout << "Prontuario invalido. Exemplo valido: AB1234567\n";
    }
}

void incluirFuncionario(No*& lista) {
    Funcionario novoFuncionario;

    cout << "\n--- Incluir funcionario ---\n";

    novoFuncionario.prontuario = lerProntuario();

    if (pesquisarFuncionario(lista, novoFuncionario.prontuario) != nullptr) {
        cout << "Erro: ja existe um funcionario cadastrado com esse prontuario.\n";
        return;
    }

    do {
        cout << "Nome: ";
        getline(cin, novoFuncionario.nome);
        novoFuncionario.nome = trim(novoFuncionario.nome);

        if (novoFuncionario.nome.empty()) {
            cout << "Nome nao pode ser vazio.\n";
        }
    } while (novoFuncionario.nome.empty());

    novoFuncionario.salario = lerSalario();

    No* novoNo = new No;
    novoNo->funcionario = novoFuncionario;
    novoNo->proximo = nullptr;

    if (lista == nullptr) {
        lista = novoNo;
    } else {
        No* atual = lista;

        while (atual->proximo != nullptr) {
            atual = atual->proximo;
        }

        atual->proximo = novoNo;
    }

    cout << "Funcionario cadastrado com sucesso.\n";
}

void excluirFuncionario(No*& lista) {
    cout << "\n--- Excluir funcionario ---\n";

    if (lista == nullptr) {
        cout << "Lista vazia.\n";
        return;
    }

    string prontuario = lerProntuario();

    No* atual = lista;
    No* anterior = nullptr;

    while (atual != nullptr && atual->funcionario.prontuario != prontuario) {
        anterior = atual;
        atual = atual->proximo;
    }

    if (atual == nullptr) {
        cout << "Funcionario nao encontrado.\n";
        return;
    }

    if (anterior == nullptr) {
        lista = atual->proximo;
    } else {
        anterior->proximo = atual->proximo;
    }

    delete atual;

    cout << "Funcionario excluido com sucesso.\n";
}

void pesquisarFuncionarioMenu(No* lista) {
    cout << "\n--- Pesquisar funcionario ---\n";

    if (lista == nullptr) {
        cout << "Lista vazia.\n";
        return;
    }

    string prontuario = lerProntuario();

    No* encontrado = pesquisarFuncionario(lista, prontuario);

    if (encontrado == nullptr) {
        cout << "Funcionario nao encontrado.\n";
    } else {
        cout << fixed << setprecision(2);
        cout << "\nFuncionario encontrado:\n";
        cout << "Prontuario: " << encontrado->funcionario.prontuario << endl;
        cout << "Nome: " << encontrado->funcionario.nome << endl;
        cout << "Salario: R$ " << encontrado->funcionario.salario << endl;
    }
}

void listarFuncionarios(No* lista) {
    cout << "\n--- Lista de funcionarios ---\n";

    if (lista == nullptr) {
        cout << "Lista vazia.\n";
        return;
    }

    No* atual = lista;
    double totalSalarios = 0;
    int quantidade = 0;

    cout << fixed << setprecision(2);

    while (atual != nullptr) {
        cout << "\nFuncionario " << quantidade + 1 << endl;
        cout << "Prontuario: " << atual->funcionario.prontuario << endl;
        cout << "Nome: " << atual->funcionario.nome << endl;
        cout << "Salario: R$ " << atual->funcionario.salario << endl;

        totalSalarios += atual->funcionario.salario;
        quantidade++;

        atual = atual->proximo;
    }

    cout << "\nQuantidade de funcionarios: " << quantidade << endl;
    cout << "Total dos salarios: R$ " << totalSalarios << endl;
}

void liberarLista(No*& lista) {
    No* atual = lista;

    while (atual != nullptr) {
        No* proximo = atual->proximo;
        delete atual;
        atual = proximo;
    }

    lista = nullptr;
}

void exibirMenu() {
    cout << "\n========== MENU ==========\n";
    cout << "0. Sair\n";
    cout << "1. Incluir\n";
    cout << "2. Excluir\n";
    cout << "3. Pesquisar\n";
    cout << "4. Listar\n";
    cout << "==========================\n";
}

int main() {
    No* lista = nullptr;
    int opcao;

    do {
        exibirMenu();
        opcao = lerOpcao();

        switch (opcao) {
            case 0:
                cout << "Encerrando o programa...\n";
                break;

            case 1:
                incluirFuncionario(lista);
                break;

            case 2:
                excluirFuncionario(lista);
                break;

            case 3:
                pesquisarFuncionarioMenu(lista);
                break;

            case 4:
                listarFuncionarios(lista);
                break;

            default:
                cout << "Opcao invalida.\n";
                break;
        }

    } while (opcao != 0);

    liberarLista(lista);

    return 0;
}