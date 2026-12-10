[English](SECURITY.md) | **Português (Brasil)**

# Política de segurança

## Estado do projeto

Hurtip Random é um software experimental em desenvolvimento.

Atualmente, não há garantia de suporte de segurança
de longo prazo.

## Limitações de segurança

A biblioteca utiliza std::mt19937_64, um gerador
pseudoaleatório não criptográfico.

Não utilize esta biblioteca para:

- Geração de senhas.
- Chaves criptográficas.
- Tokens de autenticação.
- Identificadores de sessão.
- Operações aleatórias sensíveis à segurança.

A inicialização automática não torna o gerador
criptograficamente seguro.

## Relatando vulnerabilidades

Caso encontre uma possível vulnerabilidade, utilize
o recurso de comunicação privada do GitHub, quando disponível:

https://github.com/hurtip/random/security

Caso esse recurso esteja indisponível, solicite um canal
privado sem publicar detalhes sensíveis.

Inclua:

- Uma descrição do problema.
- Etapas para reproduzi-lo.
- A versão ou commit afetado.
- O sistema operacional e compilador.
- O possível impacto.

## Erros gerais

Erros não relacionados à segurança podem ser relatados
através das Issues do GitHub:

https://github.com/hurtip/random/issues

## Divulgação responsável

Evite divulgar publicamente detalhes sensíveis de
vulnerabilidades antes que os mantenedores tenham
a oportunidade de investigá-las.
