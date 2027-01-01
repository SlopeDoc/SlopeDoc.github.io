import numpy as np
import robust_laplacian
from scipy.sparse.linalg import eigsh
import slope

deck = slope.DeckLoader()
deck.init("python", "deck.yaml")

bunny = slope.Mesh.Add("bunny.obj")
V, F = bunny.getVertices(), bunny.getFaces()

deck.registerObject("bunny", bunny)
deck.run()
