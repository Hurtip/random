[English](CHANGELOG.md) | **Português (Brasil)**

# Histórico de alterações

As alterações relevantes da Hurtip Random são documentadas aqui.

## [Não publicado]

### Adicionado

- Implementação independente de RandomEngine em C++17.
- Geração uniforme de números inteiros aleatórios.
- Geração de números decimais aleatórios.
- Geração probabilística de valores booleanos.
- Seleção aleatória de elementos.
- Embaralhamento sem modificar o array original.
- Amostragem sem reposição.
- Inicialização determinística e automática do gerador.
- Validação de intervalos seguros de inteiros.
- Validação de intervalos decimais.
- Validação de probabilidades e quantidades de amostragem.
- Operações genéricas com arrays utilizando templates C++.
- Configuração de compilação com CMake.
- Suporte opcional a ASan e UBSan.
- 82 casos de teste automatizados.
- Configuração do GitHub Actions para Linux e Windows.
- Documentação em inglês e português brasileiro.
- Exemplos propostos de utilização na Hurtip.
- Licença MIT.

### Validado

- Linux com GCC 14.2.0.
- Debug: 82/82 testes aprovados.
- Release: 82/82 testes aprovados.
- ASan e UBSan: 82/82 testes aprovados.
- Detecção de vazamentos: nenhum vazamento detectado.

### Pendente

- Validação remota da integração contínua.
- Validação de compatibilidade com Windows.
- Integração com o runtime da Hurtip.
