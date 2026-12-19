const form = document.querySelector("#controls");
const engine = document.querySelector("#engine");
const scenario = document.querySelector("#scenario");
const button = document.querySelector("#run");
const status = document.querySelector("#status");
const output = document.querySelector("#output");
const hint = document.querySelector("#hint");

function updateOptions() {
  const limited = engine.value === "1";
  for (const option of scenario.options) {
    option.disabled = limited && (option.value === "blocs" || option.value === "berger");
  }
  if (scenario.selectedOptions[0].disabled) scenario.value = "monkeys";
  hint.textContent = limited
    ? "Avec le programme 1, choisissez les singes ou l’école."
    : "Les quatre problèmes sont disponibles avec le programme 2.";
}
engine.addEventListener("change", updateOptions);
updateOptions();

form.addEventListener("submit", event => {
  event.preventDefault();
  button.disabled = true;
  status.textContent = "Exécution en cours…";
  output.textContent = "";
  const worker = new Worker(new URL("./moteur-worker.js", import.meta.url), { type: "module" });
  let timer;
  function finish() {
    clearTimeout(timer);
    worker.terminate();
    button.disabled = false;
  }
  worker.onmessage = ({ data }) => {
    finish();
    if (data.type === "result") {
      output.textContent = data.output || "Aucune sortie produite.";
      status.textContent = data.exitCode !== 0
        ? "Le programme s’est terminé avec le code " + data.exitCode + "."
        : data.output.includes("But atteint")
          ? "But atteint !"
          : "Recherche terminée. Consultez le résultat ci-dessous.";
    } else {
      status.textContent = "L’exécution n’a pas abouti.";
      output.textContent = data.message;
    }
  };
  worker.onerror = () => {
    finish();
    status.textContent = "Impossible de charger le programme.";
    output.textContent = "Vérifiez votre connexion puis réessayez.";
  };
  timer = setTimeout(() => {
    finish();
    status.textContent = "L’exécution a dépassé le temps disponible.";
    output.textContent = "Essayez un autre problème.";
  }, 15000);
  worker.postMessage({ engine: engine.value, scenario: scenario.value });
});
