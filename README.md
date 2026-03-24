Understood — here is the **corrected README.md (Ubuntu/Debian focused only, using `apt`)**.

---

# ✅ `README.md`

```markdown
# Fake Upstream (SCTP Echo Server)

This is a **minimal SCTP-based fake upstream server** used for testing telecom routing flows.

It connects to a Front-End (FE) component and behaves like a backend application by:

- Receiving payloads forwarded from TR (via FE)
- Printing raw hex dump
- Echoing the same payload back

---

## 🧠 Purpose

This tool is designed to validate:

- FE ↔ TR ↔ Upstream data flow
- Session stickiness correctness
- End-to-end routing behavior
- Basic SCTP connectivity

---

## 🏗 Architecture Context

```

[ TR ] ---> [ FE ] ---> [ Fake Upstream ]
|
<--- response (echo)

````

---

## ⚙️ How It Works

1. Opens an **SCTP socket**
2. Connects to FE network-facing port (`2915`)
3. Waits for incoming messages
4. Logs payload (hex dump)
5. Echoes payload back to FE

---

## 📦 Requirements

- Ubuntu / Debian system
- SCTP support enabled
- `libsctp` installed

---

## 🔧 Install Dependencies

```bash
sudo apt update
sudo apt install -y libsctp-dev lksctp-tools
````

---

## 🔨 Build

```bash
make
```

---

## ▶️ Run

```bash
./fake_upstream
```

Expected output:

```
Connected to FE upstream port 127.0.0.1:2915
Received X bytes from FE...
Echoed X bytes back to FE
```

---

## 🧪 Testing Flow

1. Start your FE
2. Ensure FE listens on:

   ```
   0.0.0.0:2915
   ```
3. Run fake upstream:

   ```
   ./fake_upstream
   ```
4. Send traffic from TR → FE
5. Observe:

   * Upstream receives data
   * Echo returns back correctly

---

## 🔍 Debugging

### Check SCTP listening

```bash
ss -lntp | grep 2915
```

### Verify SCTP module

```bash
lsmod | grep sctp
```

If not loaded:

```bash
sudo modprobe sctp
```

---

## 📌 Notes

* This is **not a full M3UA/SCCP implementation**
* Payload is treated as **opaque bytes**
* Useful only for **transport-level validation**

---

## 🚀 Future Enhancements

* M3UA decode/encode
* SCCP parsing
* TCAP awareness
* Traffic simulation modes (TPS control)
* Multiple concurrent connections

---

## 🧩 Use Case

Ideal for validating:

* FE Load Balancer
* Redis-backed session stickiness
* TR routing correctness
* Backend connectivity

---

## 📝 License

Internal testing utility (modify as needed)

```

---

Next Plan

👉 turn this into a **multi-connection upstream simulator** (very important for your FE scaling validation)

- N concurrent SCTP sessions  
- configurable TPS  
- latency injection  
- failure simulation  

```
