[English](ARCHITECTURE.md) | **Português (Brasil)**

# Arquitetura da biblioteca Random

## Objetivos de arquitetura

- Independência do runtime da Hurtip.
- Nenhuma dependência externa.
- Controle explícito do estado do gerador.
- Validação previsível de argumentos.
- Operações reproduzíveis com sementes.
- Manipulação genérica de arrays.
- Compatibilidade com C++17.

## Estrutura do projeto

| Caminho | Responsabilidade |
| --- | --- |
| include/hurtip/random/random.hpp | Interface pública e templates |
| src/random.cpp | Operações numéricas e validação |
| tests/random_tests.cpp | Suíte de testes automatizados |
| CMakeLists.txt | Configuração de compilação |
| .github/workflows/ci.yml | Integração contínua |

## RandomEngine

RandomEngine possui uma instância de std::mt19937_64.

Cada instância mantém seu próprio estado.
Nenhum gerador global compartilhado é necessário.

## Operações numéricas

Operações com inteiros utilizam std::uniform_int_distribution.

Operações decimais utilizam std::uniform_real_distribution.
O limite superior é excluído em intervalos com limites distintos.

Operações booleanas utilizam std::bernoulli_distribution.

Argumentos inteiros são restritos ao intervalo de inteiros
seguros da representação double.

## Operações com arrays

As operações utilizam templates C++ e std::vector.

- choice seleciona uma posição com distribuição uniforme.
- shuffle utiliza std::shuffle sobre uma cópia.
- sample utiliza seleção parcial de Fisher-Yates sobre índices.

O array original não é modificado.

A amostragem exige memória auxiliar proporcional
ao tamanho do array original.

## Inicialização do gerador

Sementes explícitas inicializam sequências determinísticas.

A inicialização automática utiliza std::random_device
e std::seed_seq.

A reprodutibilidade é suportada na mesma implementação
e ambiente, mas não é garantida entre plataformas.

## Validação e tratamento de erros

Argumentos inválidos são rejeitados utilizando exceções
padrão do C++.

A implementação utiliza std::invalid_argument e
std::out_of_range para validação de argumentos.

Argumentos rejeitados não avançam o estado do gerador.

Limites numéricos iguais e probabilidades booleanas
de zero ou um não avançam o estado do gerador.

## Segurança entre threads

O acesso simultâneo à mesma instância de RandomEngine
exige sincronização externa.

Instâncias independentes não compartilham o estado do gerador.

## Integração com o runtime

A futura camada de integração será responsável por:

- Conversão de argumentos da Hurtip.
- Registro de métodos nativos.
- Conversão de valores do runtime.
- Tradução de exceções.
- Gerenciamento do ciclo de vida do gerador.

A biblioteca independente deve permanecer livre de
cabeçalhos e tipos internos do runtime da Hurtip.

## Limitações de segurança

O gerador não é criptograficamente seguro.
