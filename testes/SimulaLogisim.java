import java.io.File;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.Arrays;
import java.util.Map;

import com.cburch.logisim.Main;
import com.cburch.logisim.circuit.Analyze;
import com.cburch.logisim.circuit.CircuitState;
import com.cburch.logisim.data.Value;
import com.cburch.logisim.file.Loader;
import com.cburch.logisim.instance.Instance;
import com.cburch.logisim.instance.StdAttr;
import com.cburch.logisim.proj.Project;
import com.cburch.logisim.std.wiring.Pin;

/** Aplica os vetores ao propagador do Logisim Evolution sem servidor gráfico. */
class SimulaLogisim {
    public static void main(String[] args) throws Exception {
        Main.headless = true;
        var loader = new Loader(null) {
            @Override public void showError(String error) {
                throw new IllegalArgumentException(error);
            }
        };
        var file = loader.openLogisimFile(new File(args[0]), Map.of());
        var project = new Project(file);
        var circuit = file.getCircuit("Fechadura");
        var state = CircuitState.createRootState(project, circuit, Thread.currentThread());
        var labels = Analyze.getPinLabels(circuit);
        int count = 0;
        try (var vectors = Files.newBufferedReader(Path.of(args[1]))) {
            var names = Arrays.stream(vectors.readLine().split(" "))
                    .map(name -> name.split("\\[")[0]).toList();
            var pins = new Instance[names.size()];
            labels.forEach((pin, name) -> pins[names.indexOf(name)] = pin);
            if (Arrays.stream(pins).anyMatch(pin -> pin == null)) {
                throw new IllegalArgumentException("Cabeçalho incompatível com o circuito");
            }

            String row;
            while ((row = vectors.readLine()) != null) {
                count++;
                var values = row.split(" ");
                for (int column = 0; column < pins.length; column++) {
                    var pin = pins[column];
                    if (Pin.FACTORY.isInputPin(pin)) {
                        Pin.FACTORY.driveInputPin(state.getInstanceState(pin), value(pin, values[column]));
                        state.markComponentAsDirty(pin.getComponent());
                    }
                }
                state.getPropagator().propagate();
                if (state.getPropagator().isOscillating()) {
                    throw new AssertionError("Oscilação na linha " + (count + 1));
                }
                for (int column = 0; column < pins.length; column++) {
                    var pin = pins[column];
                    if (!Pin.FACTORY.isInputPin(pin)) {
                        var actual = Pin.FACTORY.getValue(state.getInstanceState(pin));
                        var expected = value(pin, values[column]);
                        if (!actual.equals(expected)) {
                            throw new AssertionError("Linha " + (count + 1) + ", " + names.get(column)
                                    + " esperado " + expected + ", obtido " + actual + " | " + row);
                        }
                    }
                }
            }
        } finally {
            project.getSimulator().shutDown();
        }
        if (count == 0) {
            throw new IllegalArgumentException("Arquivo sem vetores");
        }
        System.out.println("Logisim: " + count + " vetores verificados");
        System.exit(0);
    }

    private static Value value(Instance pin, String field) {
        return Value.createKnown(pin.getAttributeValue(StdAttr.WIDTH), Long.decode(field));
    }
}
