[English](README.md) | **Português (Brasil)**

# Hurtip Random

Uma biblioteca pseudoaleatória experimental e independente para Hurtip.

Random oferece geração numérica, operações probabilísticas,
seleção aleatória, embaralhamento e amostragem sem reposição.

Desenvolvida em C++17, sem dependências externas.

## Estado atual

A implementação independente em C++ está funcional.

A integração com o runtime da Hurtip aguarda a estabilização
da interface de bibliotecas nativas.

## Funcionalidades

| Método | Descrição |
| --- | --- |
| int | Geração de números inteiros aleatórios |
| float | Geração de números decimais aleatórios |
| bool | Geração probabilística de valores booleanos |
| choice | Seleção aleatória de elementos |
| shuffle | Cópia embaralhada de um array |
| sample | Amostragem sem reposição |
| seed | Inicialização e reprodutibilidade do gerador |

## Utilização proposta na Hurtip

```hurtip
Import random

view(random.int(1, 6))
view(random.float())
view(random.bool(0.75))

Create values = [10, 20, 30, 40]

view(random.choice(values))
view(random.shuffle(values))
view(random.sample(values, 2))
```

Esses exemplos representam a API proposta e ainda não são
executáveis pelo runtime da Hurtip.

## Requisitos

- Compilador compatível com C++17.
- CMake 3.16 ou superior.
- Nenhuma dependência externa.

## Compilação

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
```

## Testes

```bash
ctest --test-dir build -C Debug --output-on-failure
```

A implementação inicial possui 82 casos de teste automatizados.

Validação local no Linux com GCC 14.2.0:

- Debug: 82/82 aprovados.
- Release: 82/82 aprovados.
- ASan e UBSan: 82/82 aprovados.
- Detecção de vazamentos: nenhum vazamento detectado.

A validação no Windows aguarda os resultados da integração contínua.

## Documentação

- [Referência da API](docs/API.pt-BR.md)
- [Arquitetura](docs/ARCHITECTURE.pt-BR.md)
- [Contribuindo](CONTRIBUTING.pt-BR.md)
- [Segurança](SECURITY.pt-BR.md)
- [Histórico de alterações](CHANGELOG.pt-BR.md)

## Segurança

Random não é uma biblioteca criptograficamente segura.

Não utilize para gerar senhas, tokens de segurança, chaves
criptográficas ou outras operações sensíveis.

## Hurtip

Projeto principal: https://github.com/hurtip/hurtip

## Licença

MIT. Consulte [LICENSE](LICENSE).
