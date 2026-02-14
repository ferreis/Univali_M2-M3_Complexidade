import pandas as pd
import matplotlib.pyplot as plt

# =========================
# LEITURA DO ARQUIVO
# =========================
caminho_arquivo_csv = "resultados.csv"
dados_csv = pd.read_csv(caminho_arquivo_csv)

# =========================
# FUNÇÃO PADRÃO DE GRÁFICO
# =========================
def criar_grafico_barras(eixo_x, eixo_y, titulo, rotacao_x=45):
    plt.figure()
    plt.bar(eixo_x, eixo_y)
    plt.xlabel(eixo_x.name)
    plt.ylabel(eixo_y.name)
    plt.title(titulo)
    plt.xticks(rotation=rotacao_x)
    plt.show()

# =========================================================
# 1. QUAL HEURÍSTICA DEMANDOU MAIS ITERAÇÕES?
# =========================================================
iteracoes_medias_por_heuristica = (
    dados_csv
    .groupby("heuristica", as_index=False)["iteracoes"]
    .mean()
    .sort_values("iteracoes", ascending=False)
)

criar_grafico_barras(
    iteracoes_medias_por_heuristica["heuristica"],
    iteracoes_medias_por_heuristica["iteracoes"],
    "Iterações médias por heurística"
)

# =========================================================
# 2. QUAL HEURÍSTICA DEMANDOU MAIS TEMPO?
# =========================================================
tempo_medio_por_heuristica = (
    dados_csv
    .groupby("heuristica", as_index=False)["tempo"]
    .mean()
    .sort_values("tempo", ascending=False)
)

criar_grafico_barras(
    tempo_medio_por_heuristica["heuristica"],
    tempo_medio_por_heuristica["tempo"],
    "Tempo médio por heurística"
)

# =========================================================
# 3. QUAL HEURÍSTICA TEVE MAIOR QUALIDADE?
# =========================================================
qualidade_media_por_heuristica = (
    dados_csv
    .groupby("heuristica", as_index=False)["valor"]
    .mean()
    .sort_values("valor", ascending=False)
)

criar_grafico_barras(
    qualidade_media_por_heuristica["heuristica"],
    qualidade_media_por_heuristica["valor"],
    "Qualidade média (valor) por heurística"
)

# =========================================================
# 4. QUAIS PARÂMETROS GERAM MAIOR QUALIDADE?
# =========================================================
qualidade_por_parametros = (
    dados_csv
    .groupby(["n", "m", "parametro"], as_index=False)["valor"]
    .mean()
    .sort_values("valor", ascending=False)
)

# Mostrar os melhores parâmetros no console
print("\nParâmetros com maior qualidade:")
print(qualidade_por_parametros.head(10))

# Gráfico focado apenas nos melhores
top_qualidade = qualidade_por_parametros.head(5)

plt.figure()
plt.bar(
    top_qualidade.index.astype(str),
    top_qualidade["valor"]
)
plt.xlabel("Combinação de parâmetros (n, m, parametro)")
plt.ylabel("Valor médio")
plt.title("Top 5 combinações de parâmetros por qualidade")
plt.show()

# =========================================================
# 5. QUAIS PARÂMETROS SÃO MAIS RÁPIDOS?
# =========================================================
tempo_por_parametros = (
    dados_csv
    .groupby(["n", "m", "parametro"], as_index=False)["tempo"]
    .mean()
    .sort_values("tempo", ascending=True)
)

print("\nParâmetros mais rápidos:")
print(tempo_por_parametros.head(10))

top_rapidos = tempo_por_parametros.head(5)

plt.figure()
plt.bar(
    top_rapidos.index.astype(str),
    top_rapidos["tempo"]
)
plt.xlabel("Combinação de parâmetros (n, m, parametro)")
plt.ylabel("Tempo médio")
plt.title("Top 5 combinações de parâmetros mais rápidas")
plt.show()
