[English](CONTRIBUTING.md) | **Português (Brasil)**

# Contribuindo com Hurtip Random

Contribuições, experimentos, relatos de erros e sugestões
são bem-vindos.

Você não precisa ser um desenvolvedor experiente em C++
para contribuir.

## Por onde começar?

1. Faça um fork do repositório.
2. Clone seu fork.
3. Crie uma branch dedicada.
4. Implemente e teste suas alterações.
5. Abra um pull request descrevendo sua contribuição.

## Requisitos de desenvolvimento

- C++17 ou superior.
- CMake 3.16 ou superior.
- Nenhuma dependência externa.

## Convenções de branches

- feature/ para novas funcionalidades.
- fix/ para correções.
- docs/ para documentação.
- test/ para melhorias nos testes.
- refactor/ para reestruturações internas.

## Diretrizes de desenvolvimento

- Preserve a independência do runtime da Hurtip.
- Evite dependências externas desnecessárias.
- Preserve os comportamentos documentados.
- Valide argumentos numéricos antes do processamento.
- Adicione testes para funcionalidades e correções.
- Mantenha código, comentários e commits em inglês.
- Mantenha a documentação em inglês e português sincronizada.

## Validação local

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

Em configurações Linux compatíveis, valide também com sanitizadores.

```bash
cmake -S . -B build-sanitizers \
    -DCMAKE_BUILD_TYPE=Debug \
    -DHURTIP_RANDOM_ENABLE_SANITIZERS=ON

cmake --build build-sanitizers

ctest --test-dir build-sanitizers --output-on-failure
```

## Pull requests

Descreva:

- O que foi alterado.
- Por que a alteração é necessária.
- Quais testes foram adicionados ou executados.
- Se algum comportamento documentado foi afetado.

As alterações devem ser revisadas antes do merge.

## Inteligência artificial

Contribuições assistidas por IA são bem-vindas.

Cada colaborador é responsável por compreender, revisar
e validar o código que envia.

## Licença

As contribuições são aceitas sob a licença MIT do projeto.
