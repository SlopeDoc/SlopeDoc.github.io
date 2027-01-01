import slope

deck = slope.DeckLoader()
deck.init("tuner", "deck.yaml")

# a point to drag in 3D, a list and a color picker
slope.Params.AddVec("handle", (0, -0.7, 0.18))
slope.Params.AddEnum("falloff", ["linear", "smooth"], "linear")
color = slope.Color("color", (0.88, 0.45, 0.27, 1))

spot = slope.Mesh.Add("spot.obj")
spot.setColor(color)
V = spot.getVertices()
deform = slope.Snippet.fn("deform", returns=3)

def animate(t):
    spot.updateMesh(deform.map(V))

spot.updater = animate
deck.registerObject("spot", spot)
deck.run()
