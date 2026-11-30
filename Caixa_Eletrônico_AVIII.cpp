#include <iostream>
#include <string>
#include <vector>

using namespace std;

// 1. Classe abstrata Conta
class Conta {
protected:
    string numero;
    string titular;
    double saldo;
    vector<string> historico; // Guarda o histórico de transações da conta

public:
    Conta(string num, string tit, double saldoInicial) {
        numero = num;
        titular = tit;
        saldo = saldoInicial;
        historico.push_back("Conta criada com saldo inicial de R$ " + to_string(saldo));
    }

    // Destrutor virtual (boa prática quando usamos herança)
    virtual ~Conta() {}

    string getNumero() {
        return numero;
    }

    void depositar(double valor) {
        if (valor > 0) {
            saldo += valor;
            historico.push_back("Deposito de R$ " + to_string(valor));
            cout << "Deposito realizado com sucesso!\n";
        } else {
            cout << "Valor invalido para deposito.\n";
        }
    }

    // Método virtual puro (torna a classe abstrata)
    virtual bool sacar(double valor) = 0;

    double consultarSaldo() {
        return saldo;
    }

    virtual void exibirDados() {
        cout << "Numero: " << numero << " | Titular: " << titular << " | Saldo: R$ " << saldo << endl;
    }

    void exibirHistorico() {
        cout << "\n--- Historico da Conta " << numero << " ---\n";
        for (int i = 0; i < historico.size(); i++) {
            cout << "- " << historico[i] << endl;
        }
    }
};

// 2. Classe ContaCorrente (herda de Conta)
class ContaCorrente : public Conta {
private:
    double limiteChequeEspecial;

public:
    ContaCorrente(string num, string tit, double saldoInicial, double limite)
        : Conta(num, tit, saldoInicial) {
        limiteChequeEspecial = limite;
    }

    // Sobrescrita do saque usando o cheque especial
    bool sacar(double valor) override {
        if (valor > 0 && (saldo + limiteChequeEspecial) >= valor) {
            saldo -= valor;
            historico.push_back("Saque de R$ " + to_string(valor));
            cout << "Saque realizado com sucesso!\n";
            return true;
        } else {
            cout << "Saldo e limite insuficientes para este saque.\n";
            return false;
        }
    }

    void exibirDados() override {
        cout << "[Conta Corrente] ";
        Conta::exibirDados();
        cout << "Limite Cheque Especial: R$ " << limiteChequeEspecial << endl;
    }
};

// 3. Classe ContaPoupanca (herda de Conta)
class ContaPoupanca : public Conta {
private:
    double taxaJuros; // Exemplo: 0.05 para 5%

public:
    ContaPoupanca(string num, string tit, double saldoInicial, double taxa)
        : Conta(num, tit, saldoInicial) {
        taxaJuros = taxa;
    }

    // Método específico da poupança
    void aplicarJuros() {
        double rendimento = saldo * taxaJuros;
        saldo += rendimento;
        historico.push_back("Juros aplicados: +R$ " + to_string(rendimento));
        cout << "Juros aplicados com sucesso! Rendimento: R$ " << rendimento << endl;
    }

    // Sobrescrita do saque (apenas saldo disponível)
    bool sacar(double valor) override {
        if (valor > 0 && saldo >= valor) {
            saldo -= valor;
            historico.push_back("Saque de R$ " + to_string(valor));
            cout << "Saque realizado com sucesso!\n";
            return true;
        } else {
            cout << "Saldo insuficiente na poupanca.\n";
            return false;
        }
    }

    void exibirDados() override {
        cout << "[Conta Poupanca] ";
        Conta::exibirDados();
        cout << "Taxa de Juros: " << (taxaJuros * 100) << "%" << endl;
    }
};

// Função simples para buscar uma conta na lista pelo número
Conta* buscarConta(vector<Conta*>& contas, string numero) {
    for (int i = 0; i < contas.size(); i++) {
        if (contas[i]->getNumero() == numero) {
            return contas[i];
        }
    }
    return nullptr;
}

// 4. Programa principal com menu interativo
int main() {
    vector<Conta*> contas; // Lista polimórfica que guarda Corrente e Poupança
    int opcao;

    do {
        cout << "\n=== CAIXA ELETRONICO ===\n";
        cout << "1. Cadastrar Conta Corrente\n";
        cout << "2. Cadastrar Conta Poupanca\n";
        cout << "3. Depositar\n";
        cout << "4. Sacar\n";
        cout << "5. Consultar Saldo e Dados\n";
        cout << "6. Aplicar Juros (Apenas Poupanca)\n";
        cout << "7. Ver Historico de Transacoes\n";
        cout << "0. Sair\n";
        cout << "Escolha uma opcao: ";
        cin >> opcao;

        if (opcao == 1) {
            string num, tit;
            double saldo, limite;
            cout << "Numero da conta: ";
            cin >> num;
            cout << "Nome do titular: ";
            cin.ignore();
            getline(cin, tit);
            cout << "Saldo inicial: ";
            cin >> saldo;
            cout << "Limite do cheque especial: ";
            cin >> limite;

            contas.push_back(new ContaCorrente(num, tit, saldo, limite));
            cout << "Conta Corrente cadastrada!\n";

        } else if (opcao == 2) {
            string num, tit;
            double saldo, taxa;
            cout << "Numero da conta: ";
            cin >> num;
            cout << "Nome do titular: ";
            cin.ignore();
            getline(cin, tit);
            cout << "Saldo inicial: ";
            cin >> saldo;
            cout << "Taxa de juros (ex: 0.05 para 5%): ";
            cin >> taxa;

            contas.push_back(new ContaPoupanca(num, tit, saldo, taxa));
            cout << "Conta Poupanca cadastrada!\n";

        } else if (opcao == 3) {
            string num;
            double valor;
            cout << "Numero da conta: ";
            cin >> num;
            Conta* c = buscarConta(contas, num);

            if (c != nullptr) {
                cout << "Valor do deposito: ";
                cin >> valor;
                c->depositar(valor);
            } else {
                cout << "Conta nao encontrada.\n";
            }

        } else if (opcao == 4) {
            string num;
            double valor;
            cout << "Numero da conta: ";
            cin >> num;
            Conta* c = buscarConta(contas, num);

            if (c != nullptr) {
                cout << "Valor do saque: ";
                cin >> valor;
                c->sacar(valor); // Polimorfismo: chama o sacar() da classe certa
            } else {
                cout << "Conta nao encontrada.\n";
            }

        } else if (opcao == 5) {
            string num;
            cout << "Numero da conta: ";
            cin >> num;
            Conta* c = buscarConta(contas, num);

            if (c != nullptr) {
                c->exibirDados(); // Polimorfismo: exibe os dados específicos
            } else {
                cout << "Conta nao encontrada.\n";
            }

        } else if (opcao == 6) {
            string num;
            cout << "Numero da conta poupanca: ";
            cin >> num;
            Conta* c = buscarConta(contas, num);

            if (c != nullptr) {
                // Verifica se a conta encontrada realmente é uma ContaPoupanca
                ContaPoupanca* cp = dynamic_cast<ContaPoupanca*>(c);
                if (cp != nullptr) {
                    cp->aplicarJuros();
                } else {
                    cout << "Erro: Juros so podem ser aplicados em Conta Poupanca!\n";
                }
            } else {
                cout << "Conta nao encontrada.\n";
            }

        } else if (opcao == 7) {
            string num;
            cout << "Numero da conta: ";
            cin >> num;
            Conta* c = buscarConta(contas, num);

            if (c != nullptr) {
                c->exibirHistorico();
            } else {
                cout << "Conta nao encontrada.\n";
            }
        }

    } while (opcao != 0);

    // Limpa a memória antes de encerrar
    for (int i = 0; i < contas.size(); i++) {
        delete contas[i];
    }

    cout << "Sistema encerrado.\n";
    return 0;
}