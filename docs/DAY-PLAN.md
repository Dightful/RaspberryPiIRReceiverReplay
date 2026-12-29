# One-day plan

Allow about seven focused hours, with breaks. The starter code is provided so the day can focus on understanding the hardware, reviewing changes and using CI. Receiver identification and protocol compatibility may take longer.

| Time | Work | Evidence |
|---|---|---|
| 30 min | Read the overview and identify the Pi pins and receiver | Annotated pin table and receiver datasheet, or a recorded identification blocker |
| 60 min | Run the core simulator and tests, then wire and test both LEDs | CLI output and a circuit sketch |
| 90 min | Review GPIO ownership and edge capture, then capture one remote button | Capture CSV and notes on idle and active levels |
| 90 min | Decode buttons, create bindings and try live control | Four working actions or a documented protocol limitation |
| 60 min | Complete the four GitHub reviews and merges in order | PR links and Jenkins build results |
| 45 min | Try the optional 2N2222 switch if its pinout is verified | Current calculation and updated sketch |
| 45 min | Run the final tests and prepare interview notes | Test summary, demo and one problem you investigated |

The GitHub steps can be interleaved with the hardware work. If the receiver cannot be identified, finish the simulator, LED circuit, reviews and CI. Record the receiver as unverified and use the synthetic replay demo. Skip the transistor exercise if the pinout is uncertain or time is short.

## Interview preparation

- Explain the path from an IR pulse to a GPIO edge, decoded frame, action and LED output.
- Show how the Python adapter requests Linux GPIO lines and how the C header check verifies ABI assumptions.
- Explain why a held button's NEC repeat frame is ignored and how malformed data is handled.
- Describe the resistor calculation and the difference between a standard NPN and a Darlington.
- Show a real PR comment, merge and Jenkins build. Be clear about what you personally tested and what remains unverified.
- Explain one question you investigated and what evidence changed your understanding.
