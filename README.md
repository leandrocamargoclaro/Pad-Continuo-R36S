# PAD Continuo R36S · 2.2

Sintetizador de pad contínuo para o R36S com ArkOS e para navegador. Combine três camadas, escolha a nota e uma das 18 estruturas harmônicas e regule o som enquanto toca.

[Instalador do R36S 2.2](https://github.com/leandrocamargoclaro/Pad-Continuo-R36S/raw/main/instalador/PAD_Continuo_R36S_v2_2.zip) · [Manual do console](pad22/LEIA-ME.txt) · [Simulador online do proprietário](https://padtrio-r36s-lc.leandrocamargoclaro.chatgpt.site) · [Baixar simulador HTML](https://github.com/leandrocamargoclaro/Pad-Continuo-R36S/raw/main/PAD_Continuo_R36S.html)

## Para tocar

Comece com o volume baixo. No R36S, pressione **A** uma vez para sustentar o pad. No navegador, clique em **Tocar pad**. As setas horizontais transpõem um semitom e as verticais, um tom. **X** alterna entre maior e menor, e **Y** muda as sétimas na tela Ao vivo. Para parar, pressione **A** novamente ou clique em **Parar pad**.

O medidor estéreo fica no alto da tela. As barras mostram o nível RMS e os traços brancos marcam os picos, em dBFS. A leitura numérica retém os picos de amostra por meio segundo. O volume físico do dispositivo não interfere na medição.

## Controles da versão 2.2

No R36S, pressione **B** duas vezes a partir de Ao vivo e navegue com **L1 / R1**. Selecione o parâmetro com cima e baixo e ajuste com esquerda e direita.

| Função | R36S | Simulador |
| --- | --- | --- |
| Filtro geral | Use o analógico calibrado em qualquer tela. Na página **XY**, **X** alterna o bypass e **Y** recalibra. | Arraste o ponto em **Filtro e envelope** ou use os dois controles deslizantes. |
| Envelope | **ENV** mostra o ataque, o decaimento, a sustentação e a soltura. | Altere os quatro controles abaixo do gráfico. O ponto branco acompanha a amplitude. |
| Equalizador | **EQ 7** permite zerar a banda com **X** ou todas com **Y**. | Em **EQ 7 e efeitos**, ajuste cada ganho. Clique na frequência para zerar a banda. |
| Ambiência | **FX** ajusta reverb, shimmer, cauda e Master. | Use **EQ 7 e efeitos** e o Master na barra de painéis. |
| Mixer | Pressione **B** uma vez a partir de Ao vivo. **X** silencia e **Y** isola a voz. | Em **Camadas**, use os botões de ativação e solo. |
| Ajustes | **START** salva. **SELECT** no editor recupera. | **Salvar** e **Recuperar** usam o armazenamento local do navegador. |

O movimento horizontal regula a frequência de corte de 60 Hz a 18 kHz. Para a direita, o filtro abre. Para cima, a ressonância aumenta. Solte o analógico para manter a regulagem. O filtro atua na soma das camadas antes dos efeitos, preservando o filtro individual de cada voz.

O EQ estéreo possui sete bandas com Q de 1,05 e ganho de −12 a +12 dB em passos de 1 dB. As frequências centrais são 63 Hz, 160 Hz, 400 Hz, 1 kHz, 2,5 kHz, 6,3 kHz e 16 kHz. O EQ também atua sobre a cauda dos efeitos.

| Envelope ADSR | Equalizador | Filtro XY |
| --- | --- | --- |
| ![Editor do envelope](telas/envelope.png) | ![Equalizador](telas/eq7.png) | ![Filtro geral](telas/filtro.png) |

## Instalação no R36S

Aplicativo experimental para Linux ARM64 com SDL2. A verificação no aparelho físico está pendente.

1. Desligue o R36S e faça uma cópia de segurança do cartão.
2. Extraia o [ZIP 2.2](instalador/PAD_Continuo_R36S_v2_2.zip) em `EASYROMS/ports/`. Mantenha `PAD Continuo R36S 2.2.sh` e `pad22/` lado a lado. O aplicativo pode coexistir com as versões anteriores e com os jogos.
3. Para importar material próprio, confira as [instruções para as camadas WAV](pad22/samples/INSTRUCOES.txt). Quem usa a 2.1 pode copiar os WAVs e o arquivo de afinação de `padcamadas/samples/` para `pad22/samples/`. Para aproveitar o ajuste anterior, copie também `pad.dat` para `pad22/`. A conversão dos três ganhos de EQ é aproximada. O filtro geral começa em bypass quando há migração.
4. Ejete o cartão, ligue o console e abra **Ports → PAD Continuo R36S 2.2**. Siga os 12 passos dos botões com os analógicos em repouso.
5. Mova o analógico direito para a direita, solte, mova para cima e solte. Pode usar o esquerdo seguindo o mesmo procedimento. Se optar por pular com **B**, ajuste o filtro pelas setas na página **XY**.
6. Para sair, salve e segure **START + SELECT**. Em caso de falha, consulte `pad22/log.txt`.

![Tela Ao vivo renderizada pelo aplicativo](telas/ao_vivo.png)

## Simulador

A versão online é privada. Para usar o simulador sem a conta autorizada, baixe o HTML e abra no Chrome ou Safari. O motor de áudio está incorporado ao arquivo. O navegador oferece os seis timbres sintetizados. A leitura de WAVs locais está disponível no console.

Use **A** ou **Espaço** para tocar ou parar, **L / R** para trocar o acorde e **B** para alternar os painéis. Clique em **?** para consultar a ajuda.

## Desenvolvimento

O [aplicativo nativo](pad22/src/trio.c) usa SDL2. O [motor Web](web/synth.c) usa WebAssembly. Ambos compartilham o [motor de síntese](pad22/src/engine.h) e o [processamento do filtro, envelope, EQ e medidores](pad22/src/master.h). Consulte a [licença da fonte](pad22/fonte.txt).

Para compilar os dois destinos com Zig e montar o HTML, execute na raiz

```sh
zig cc -O3 -s -target aarch64-linux-gnu.2.17 pad22/src/trio.c -o pad22/trio -ldl -lm
zig cc -target wasm32-wasi -O3 -s -mexec-model=reactor -Wl,--export=init -Wl,--export=render -Wl,--export=set -Wl,--export=reading web/synth.c -o web/synth.wasm
python3 web/build.py
```

O último comando gera `index.html` e `PAD_Continuo_R36S.html` a partir do binário WebAssembly incluído. É possível hospedar apenas o arquivo `index.html` em um servidor estático.

No Linux com GCC e Node.js, execute `sh tests/test.sh` para conferir a resposta do EQ, a leitura RMS e de pico, os eixos simulados, o envelope, o armazenamento de ajustes e o áudio Web em três taxas de saída. Para conferir a distribuição no macOS, execute `shasum -a 256 -c SHA256SUMS`.

A pasta [padtrio2](padtrio2/) e o [instalador 2.0](instalador/PAD_Continuo_R36S_v2.zip) preservam a versão anterior do aplicativo.
