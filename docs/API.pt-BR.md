[English](API.md) | **Português (Brasil)**

# API da biblioteca Random

A biblioteca Random oferece geração de números pseudoaleatórios,
operações probabilísticas e manipulação aleatória de arrays.

## Estado atual

Experimental e em desenvolvimento.

A biblioteca é implementada de forma independente em C++17.
A integração com o runtime da Hurtip será realizada após a
estabilização da interface de bibliotecas nativas.

## Utilização

```hurtip
Import random
```

Os exemplos em Hurtip apresentados neste documento representam
a API proposta e ainda não são executáveis pelo runtime da linguagem.

## Métodos

### int(min, max)

Retorna um número inteiro aleatório com distribuição uniforme
dentro do intervalo inclusivo [min, max].

```hurtip
view(random.int(1, 6))
```

Regras:

- Ambos os argumentos devem ser números inteiros finitos.
- O mínimo não pode ser maior que o máximo.
- Limites iguais retornam o valor especificado.
- Limites suportados: -9007199254740991 a 9007199254740991.

### float()

Retorna um número pseudoaleatório com distribuição uniforme
dentro do intervalo [0, 1), excluindo 1.

```hurtip
view(random.float())
```

### float(min, max)

Retorna um número pseudoaleatório dentro do intervalo
[min, max), excluindo o limite superior.

```hurtip
view(random.float(1.5, 10.5))
```

Regras:

- Ambos os argumentos devem ser números finitos.
- O mínimo não pode ser maior que o máximo.
- Limites iguais retornam o valor especificado.
- Intervalos que não podem ser representados com segurança
  são rejeitados.

### bool()

Retorna True ou False com a mesma probabilidade.

```hurtip
view(random.bool())
```

### bool(probability)

Retorna True de acordo com a probabilidade especificada.

```hurtip
view(random.bool(0.75))
```

Regras:

- A probabilidade deve ser um número finito entre 0 e 1.
- Uma probabilidade igual a 0 sempre retorna False.
- Uma probabilidade igual a 1 sempre retorna True.

### choice(array)

Retorna um elemento selecionado aleatoriamente de um array.

```hurtip
Create values = [10, 20, 30]
view(random.choice(values))
```

Regras:

- O array não pode estar vazio.
- Todas as posições possuem a mesma probabilidade de seleção.
- O array original não é modificado.

### shuffle(array)

Retorna uma cópia do array com os elementos embaralhados.

```hurtip
Create values = [1, 2, 3, 4, 5]
view(random.shuffle(values))
```

Regras:

- Arrays vazios são suportados.
- Arrays com apenas um elemento são suportados.
- O array original não é modificado.
- Os tipos e valores dos elementos são preservados.

### sample(array, count)

Retorna elementos selecionados aleatoriamente, sem reposição.

```hurtip
Create values = [1, 2, 3, 4, 5]
view(random.sample(values, 3))
```

Regras:

- A quantidade deve ser um número inteiro não negativo.
- A quantidade não pode exceder o tamanho do array.
- Uma quantidade igual a zero retorna um array vazio.
- Cada posição pode ser selecionada apenas uma vez.
- Valores duplicados podem aparecer caso estejam presentes
  no array original.
- O array original não é modificado.
- O resultado é retornado em ordem aleatória de seleção.

### seed(value)

Inicializa o gerador pseudoaleatório com uma semente determinística.

```hurtip
random.seed(42)
view(random.int(1, 100))
```

Regras:

- A semente deve ser um número inteiro, finito e não negativo.
- São suportadas sementes entre 0 e 9007199254740991.
- Sementes e sequências de operações idênticas produzem resultados
  reproduzíveis na mesma implementação e ambiente.
- A reprodução de resultados entre plataformas diferentes
  não é garantida.

### seed()

Reinicializa o gerador utilizando a fonte de aleatoriedade
disponibilizada pelo sistema.

```hurtip
random.seed()
```

O comportamento de retorno das operações de seed na Hurtip
será definido durante a integração com o runtime.

## Tratamento de erros

A implementação independente em C++ deve rejeitar:

- Argumentos numéricos inválidos.
- Números não finitos.
- Intervalos de inteiros não suportados.
- Intervalos inválidos.
- Probabilidades inválidas.
- Seleção de elementos em arrays vazios.
- Quantidades inválidas de elementos para amostragem.

A validação específica dos argumentos do runtime e a conversão
dos erros serão realizadas pela futura camada de integração.

## Segurança

Esta biblioteca utiliza um gerador de números pseudoaleatórios.

Não deve ser utilizada para gerar chaves criptográficas,
tokens de segurança, senhas ou outras operações que exijam
segurança criptográfica.

## Compatibilidade

- C++17 ou superior.
- Linux e Windows.
- Sem dependências externas.
- Sem dependência direta do runtime da Hurtip.
