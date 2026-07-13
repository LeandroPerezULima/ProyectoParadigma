--Tipo Nota que representa una de las fila de Historial
data Nota = Nota {estudiante :: String, curso :: String, valorNota  :: Int} deriving (Show, Eq, Ord)

--Descompone el historial en un arreglo separandolo por comas.
separarComas :: String -> [String]
separarComas [] = [""]
separarComas (c:cs)
  | c == ','  = "" : resto
  | otherwise = (c : primero) : siguientes
  where
    resto = separarComas cs
    (primero:siguientes) = resto
 
--Transforma el valor separado en el data Nota 
lineaANota :: String -> Nota
lineaANota linea =
  let [estudiantePasar, cursoPasar, notaTexto] = separarComas linea in Nota estudiantePasar cursoPasar (read notaTexto :: Int)
 
--Lee el archvio historial 
leerHistorial :: FilePath -> IO [Nota]
leerHistorial ruta = do
  contenido <- readFile ruta
  let (_encabezado:lineasDeDatos) = lines contenido
      lineasDatos = filter (\linea -> not (null linea)) lineasDeDatos
  return (map lineaANota lineasDatos)
  

--Funciones sobre las notas
notasEstudiante :: String -> [Nota] -> [Nota]
notasEstudiante nombreEst notas = filter (\n -> estudiante n == nombreEst) notas
 
estaAprobado :: Nota -> Bool
estaAprobado n = valorNota n >= 11
 
cursosAprobados :: [Nota] -> [Nota]
cursosAprobados notas = filter estaAprobado notas
 
cursosDesaprobados :: [Nota] -> [Nota]
cursosDesaprobados notas = filter (not . estaAprobado) notas
 
promedio :: [Nota] -> Double
promedio [] = 0
promedio notas =
  let total    = foldr (\n acc -> valorNota n + acc) 0 notas
      cantidad = length notas
  in fromIntegral total / fromIntegral cantidad
 
contarporResultado :: [Nota] -> (Int, Int)
contarporResultado notas =
  (length (cursosAprobados notas), length (cursosDesaprobados notas))
 
clasificarRendimiento :: Double -> String
clasificarRendimiento prom
  | prom >= 16 = "Alto"
  | prom >= 13 = "Medio"
  | otherwise  = "Bajo"
 
hacerRecomendacion :: String -> String
hacerRecomendacion rendimiento
  | rendimiento == "Alto"  = "El estudiante tiene buen rendimiento y puede llevar cursos de mayor dificultad."
  | rendimiento == "Medio" = "El estudiante tiene un rendimiento aceptable y  puede continuar normalmente con sus cursos."
  | otherwise              = "Se recomienda reforzar cursos base"
 
--Lista de curso, se queda solo con los cursos para que se impriman bien
listaDeCursos :: [Nota] -> String
listaDeCursos [] = "Ninguno"
listaDeCursos notas = unirComas (map curso notas)
 
--Pega los strings en notas. 
unirComas :: [String] -> String
unirComas []     = ""
unirComas [x]    = x
unirComas (x:xs) = x ++ ", " ++ unirComas xs
 
redondearDosDecimales :: Double -> Double
redondearDosDecimales x = fromIntegral (round (x * 100) :: Int) / 100
 

--consola  
main :: IO ()
main = do
  todasLasNotas <- leerHistorial "../data/historial.csv"
  nombreEst <- getLine
  let notasEst = notasEstudiante nombreEst todasLasNotas
 
  if null notasEst
    then print "No se encontraron datos para ese estudiante."
    else do
      let prom              = promedio notasEst
          aprobados         = cursosAprobados notasEst
          desaprobados      = cursosDesaprobados notasEst
          (numAprobados, numDesaprobados) = contarporResultado notasEst
          rendimiento       = clasificarRendimiento prom
          recomendacion     = hacerRecomendacion rendimiento
 
      print ("Estudiante: " ++ nombreEst)
      print ("Promedio: " ++ show (redondearDosDecimales prom))
      print ("Cursos aprobados: " ++ listaDeCursos aprobados)
      print ("Cursos desaprobados: " ++ listaDeCursos desaprobados)
      print ("Total aprobados: " ++ show numAprobados ++ ", Total desaprobados: " ++ show numDesaprobados)
      print ("Rendimiento: " ++ rendimiento)
      print ("Recomendacion: " ++ recomendacion)