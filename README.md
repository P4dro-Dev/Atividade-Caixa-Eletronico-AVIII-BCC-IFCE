# 🏧| Sistema de Caixa Eletrônico — Programação Orientada a Objetos

Implementação em **C++** de um sistema bancário de caixa eletrônico desenvolvido para a disciplina de **Linguagem de Programação I**. O projeto aplica os pilares da Programação Orientada a Objetos (POO) a partir de uma especificação UML, gerenciando operações de Conta Corrente e Conta Poupança com registro de histórico.

---

## 📋| Sobre o Projeto

O sistema simula o funcionamento de um terminal de autoatendimento bancário via linha de comando (CLI), permitindo o cadastro de diferentes modalidades de contas e a execução de operações financeiras respeitando as regras de negócio de cada tipo de conta:

* **Conta Corrente:** Permite saques utilizando o saldo disponível somado ao limite de cheque especial.
* **Conta Poupança:** Restringe os saques ao saldo disponível em conta e permite a aplicação de rendimentos baseados em uma taxa de juros.
* **Histórico de Transações:** Todas as movimentações (abertura, depósitos, saques e rendimentos) são registradas individualmente em cada conta.

---

## | Conceitos de POO Aplicados

* **Abstração:** A classe base `Conta` define o contrato comum das contas bancárias e utiliza um método virtual puro (`sacar`), impedindo sua instanciação direta.
* **Herança:** As classes `ContaCorrente` e `ContaPoupanca` herdam atributos (`numero`, `titular`, `saldo`) e comportamentos (`depositar`, `consultarSaldo`) da classe `Conta`.
* **Polimorfismo:** O armazenamento de ponteiros da classe base (`vector<Conta*>`) permite manipular diferentes tipos de contas de forma uniforme, executando as versões sobrescritas (`override`) de `sacar()` e `exibirDados()` em tempo de execução, além da verificação segura de tipo com `dynamic_cast` para aplicação de juros.
* **Encapsulamento:** Atributos protegidos (`protected`) e privados (`private`) garantem que o saldo e os limites só sejam alterados por meio dos métodos validados de cada classe.

---

## 📐| Estrutura UML do Sistema

```
                  +----------------------------------+
                  |         <<abstract>>             |
                  |             Conta                |
                  +----------------------------------+
                  | # numero: string                 |
                  | # titular: string                |
                  | # saldo: double                  |
                  +----------------------------------+
                  | + depositar(valor: double): void |
                  | + sacar(valor: double): bool     |
                  | + consultarSaldo(): double       |
                  | + exibirDados(): void            |
                  +----------------------------------+
                                   ▲
                                   |
                 +-----------------+-----------------+
                 |                                   |
+----------------------------------+ +----------------------------------+
|          ContaCorrente           | |          ContaPoupanca           |
+----------------------------------+ +----------------------------------+
| - limiteChequeEspecial: double   | | - taxaJuros: double              |
+----------------------------------+ +----------------------------------+
| + sacar(valor: double): bool     | | + aplicarJuros(): void           |
| + exibirDados(): void            | | + sacar(valor: double): bool     |
+----------------------------------+ | + exibirDados(): void            |
                                     +----------------------------------+
```

⚙️| Funcionalidades
```
Cadastrar Conta Corrente (com definição de limite de cheque especial).

Cadastrar Conta Poupança (com definição de taxa de juros).

Realizar Depósito (disponível para ambos os tipos de conta).

Realizar Saque (validação automática de limite ou saldo conforme o tipo da conta).

Consultar Saldo e Dados (exibição detalhada das informações da conta).

Aplicar Juros (exclusivo para Conta Poupança).

Exibir Histórico de Transações (extrato completo das operações realizadas na conta).
```
🚀| Como Executar o Projeto
```

Pré-requisitos
Compilador C++ instalado (g++ ou clang++) com suporte ao padrão C++11 ou superior.

Passo a passo
Clone o repositório:

Bash
git clone [https://github.com/P4dro-Dev/nome-do-seu-repositorio.git](https://github.com/P4dro-Dev/nome-do-seu-repositorio.git)
cd nome-do-seu-repositorio
Compile o código-fonte:

Bash
g++ -std=c++11 main.cpp -o caixa_eletronico
Execute o programa:

Linux / macOS:

Bash
./caixa_eletronico
Windows:

DOS
caixa_eletronico.exe

```

## 🖥️| Exemplo de Uso

```
=== CAIXA ELETRONICO ===
1. Cadastrar Conta Corrente
2. Cadastrar Conta Poupanca
3. Depositar
4. Sacar
5. Consultar Saldo e Dados
6. Aplicar Juros (Apenas Poupanca)
7. Ver Historico de Transacoes
0. Sair
Escolha uma opcao: 1
Numero da conta: 1001
Nome do titular: Joao Silva
Saldo inicial: 500
Limite do cheque especial: 200
Conta Corrente cadastrada!
```
🛠️| Tecnologias Utilizadas
```
Linguagem: C++ (STL: iostream, string, vector)

Paradigma: Programação Orientada a Objetos (POO)
```
