"""Exercise core and optional VST3 host on a known rhythmic fixture."""
import argparse
import csv
from pathlib import Path
import subprocess
import tempfile

def run(*args):
    subprocess.run([str(x) for x in args], check=True)

def read(path):
    with open(path, newline="") as f:
        return list(csv.DictReader(f))

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("wav2mid")
    parser.add_argument("weights")
    parser.add_argument("audio")
    parser.add_argument("--host")
    parser.add_argument("--bundle")
    a = parser.parse_args()
    with tempfile.TemporaryDirectory() as temp:
        tmp = Path(temp)
        outputs = {}
        for meter, beats, subdiv in (("4/4", 4, 4), ("3/4", 3, 4), ("6/8", 2, 6), ("12/8", 4, 6)):
            tag = meter.replace("/", "-")
            prefix = tmp / tag
            run(a.wav2mid, a.audio, prefix, "--weights", a.weights, "--meter", meter)
            events = Path(str(prefix) + "_events.csv")
            steps = read(str(prefix) + "_steps.csv")
            frames = read(str(prefix) + "_frames.csv")
            notes = [x for x in read(events) if int(x["on"])]
            assert notes, f"{meter}: no note-ons"
            assert steps, f"{meter}: no planned steps"
            assert all(0 <= int(x["step_in_bar"]) < beats * subdiv for x in steps), meter
            assert all(0 <= int(x["downbeat_slot"]) < beats for x in frames), meter
            assert {int(x["step_in_bar"]) for x in steps if int(x["playing"])} == set(range(beats * subdiv)), meter
            assert all((int(x["step"]) - int(x["step_in_bar"])) % subdiv == 0 for x in steps), meter
            for block in (64, 1024):
                other = tmp / f"{tag}-{block}"
                run(a.wav2mid, a.audio, other, "--weights", a.weights, "--meter", meter, "--block", block)
                assert events.read_bytes() == Path(str(other) + "_events.csv").read_bytes(), (meter, block)
            outputs[meter] = events.read_bytes()
            if a.host:
                assert a.bundle
                for variant in ("FX", "Instrument"):
                    target = tmp / f"{tag}-{variant}.csv"
                    run(a.host, a.bundle, a.audio, target, "--class", variant, "--meter", meter)
                    assert target.read_bytes() == outputs[meter], (meter, variant)
            print(f"{meter}: {len(notes)} note-ons; grid and block-size checks passed", flush=True)
        assert len(set(outputs.values())) == 4, "Meters should produce different grooves"

if __name__ == "__main__":
    main()
