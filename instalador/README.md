# Downloads para o R36S com ArkOS

Para testar antes de instalar, [abra o simulador on-line 2.6](https://pad-r36s-simulador.leandrocamargoclaro.chatgpt.site) e clique em **Tocar pad**. [Controles no navegador](../docs/2.6.md#simulador)

**[Baixar o PAD Contínuo 2.6 para o R36S](https://github.com/leandrocamargoclaro/Pad-Continuo-R36S/raw/main/instalador/PAD_Continuo_R36S_v2_6.zip)** · 147,5 KiB · Linux ARM64

Baixe apenas uma versão para começar. Cada ZIP é independente e já inclui o executável, o inicializador, o código-fonte da versão e as instruções. É possível tocar com os sintetizadores internos sem internet e sem baixar áudios.

| Download direto | Tamanho | Inicializador | Pasta | Recursos da versão |
| --- | ---: | --- | --- | --- |
| [Baixar ZIP 2.6](https://github.com/leandrocamargoclaro/Pad-Continuo-R36S/raw/main/instalador/PAD_Continuo_R36S_v2_6.zip) | 147,5 KiB | `PAD Continuo R36S 2.6.sh` | `pad26/` | Master único, bateria, reverb e eco por pista |
| [Baixar ZIP 2.5](https://github.com/leandrocamargoclaro/Pad-Continuo-R36S/raw/main/instalador/PAD_Continuo_R36S_v2_5.zip) | 136,1 KiB | `PAD Continuo R36S 2.5.sh` | `pad25/` | Novos controles, calibração da direita, barra de volume e CPU |
| [Baixar ZIP 2.4](https://github.com/leandrocamargoclaro/Pad-Continuo-R36S/raw/main/instalador/PAD_Continuo_R36S_v2_4.zip) | 126,3 KiB | `PAD Continuo R36S 2.4.sh` | `pad24/` | Controles anteriores, tempo de Fade e sobreposição |
| [Baixar ZIP 2.3](https://github.com/leandrocamargoclaro/Pad-Continuo-R36S/raw/main/instalador/PAD_Continuo_R36S_v2_3.zip) | 117,9 KiB | `PAD Continuo R36S 2.3.sh` | `pad23/` | Página BIB com suporte ao banco opcional de 12 notas |
| [Baixar ZIP 2.2](https://github.com/leandrocamargoclaro/Pad-Continuo-R36S/raw/main/instalador/PAD_Continuo_R36S_v2_2.zip) | 116,7 KiB | `PAD Continuo R36S 2.2.sh` | `pad22/` | EQ de sete bandas, medidor estéreo, envelope e filtro XY |
| [Baixar ZIP 2.1](https://github.com/leandrocamargoclaro/Pad-Continuo-R36S/raw/main/instalador/PAD_Continuo_R36S_v2_1.zip) | 99,7 KiB | `PAD Continuo R36S 2.1.sh` | `padcamadas/` | Mixer e três camadas com suporte a WAVs próprios |
| [Baixar ZIP 2.0](https://github.com/leandrocamargoclaro/Pad-Continuo-R36S/raw/main/instalador/PAD_Continuo_R36S_v2.zip) | 91,3 KiB | `PAD Continuo R36S.sh` | `padtrio2/` | Síntese em três camadas e seleção de acordes |

[Manual 2.6](../docs/2.6.md) · [Manual 2.5](../docs/2.5.md) · [Manual 2.4](../docs/2.4.md) · [Manual 2.2](../docs/2.2.md) · [Somas SHA-256](../SHA256SUMS) · [Página do projeto](../README.md)

## Como instalar a versão 2.6

1. Extraia `PAD_Continuo_R36S_v2_6.zip` no computador. No Mac, dê dois cliques no arquivo. No Windows, escolha **Extrair Tudo**.
2. Desligue o console e faça uma cópia de segurança do cartão. Com um só cartão, use **TF1-OS**. O **TF2-GAME** pode ficar vazio. Cancele qualquer pedido de formatação.
3. Na partição **EASYROMS**, abra **ports**. Copie o arquivo `PAD Continuo R36S 2.6.sh` e a pasta completa `pad26/` diretamente para essa pasta, lado a lado. O caminho do executável deve ser `EASYROMS/ports/pad26/trio`.
4. Se usava a 2.5, siga a [migração de ajustes e WAVs](../docs/2.6.md#migracao). Guarde a pasta antiga até testar a nova.
5. Ejete o cartão, recoloque-o e ligue o R36S com os analógicos em repouso. Abra **PORTS → PAD Continuo R36S 2.6** e siga a [calibração](../docs/2.6.md#calibracao).
6. Abaixe o volume físico e pressione **A**. Na instalação nova, a tela mostra **C5**, com fundamental **C3** e harmonia **Quinta**. Pressione **A** novamente para parar. **START** salva seu ajuste e **START + SELECT** encerra o aplicativo.

Para instalar outra versão, use o inicializador e a pasta da linha correspondente na tabela. Você pode manter versões diferentes no mesmo cartão. Se já tiver a mesma versão, guarde a pasta existente e o atalho antes de substituir os arquivos. Preserve os WAVs pessoais, `base.txt`, `pad.dat` e a calibração.

![Versão pública 2.6 em execução com os três timbres sintetizados e sinal estéreo](../telas/2.6/inicio.png)

*O exemplo usa dados simulados de CPU e bateria.*

## O que acompanha os instaladores

- A síntese interna oferece **Veludo, Cordas, Coral, Vidro, Órgão e Analógico**. Até três timbres podem tocar juntos.
- A partir da versão 2.1, você pode usar amostras próprias com os nomes `1.wav`, `2.wav` e `3.wav` na pasta `samples/` da versão instalada. Consulte `samples/INSTRUCOES.txt` para o formato e a nota de origem.
- As gravações de terceiros **PADS**, **Minor** e **Ennui** ficam fora dos ZIPs públicos. A partir da 2.3, **Trio sintetizado** funciona sem elas. As demais opções da página **BIB** dependem dos respectivos arquivos. Na 2.3, a indicação **Banco incompleto** é esperada quando o banco opcional está ausente.
- Se você já possui os WAVs preparados e autorizados para uso local, feche o aplicativo e copie os arquivos compatíveis para `ennui/` (2.3 a 2.6) e `pads/` (2.4 a 2.6). Confira `BIBLIOTECA.txt` dentro de cada pasta. Reabra o aplicativo e escolha o timbre em **BIB**. Para WAVs pessoais comuns, use `samples/`.

## Verificar o arquivo baixado

Na pasta em que salvou o ZIP, execute o comando do seu sistema. Compare o resultado com a linha do mesmo arquivo em [SHA256SUMS](../SHA256SUMS).

**macOS**

```bash
shasum -a 256 PAD_Continuo_R36S_v2_6.zip
```

**Windows PowerShell**

```powershell
Get-FileHash -Algorithm SHA256 .\PAD_Continuo_R36S_v2_6.zip
```

Os arquivos foram conferidos quanto à integridade do ZIP, à estrutura de instalação e à arquitetura ARM64. O motor de áudio de cada versão foi testado por software com os timbres internos. A validação no console físico ainda está pendente.
