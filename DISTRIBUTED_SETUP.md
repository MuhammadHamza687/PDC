# Distributed MPI Execution Guide - Part 4

## Overview
This guide explains how to run the MPI Merge Sort program across **two different computers** connected via network.

---

## 🖥️ Prerequisites

### Requirements for Both Machines:
1. **Same OS** (preferably Linux or both Windows)
2. **MPI installed** (OpenMPI, MS-MPI, or MPICH)
3. **Network connectivity** (both machines on same network)
4. **Compiled executable** (mpi_mergesort)
5. **SSH access** (for Linux/Mac) or Windows Remote Execution

---

## 📝 Setup Instructions

### Option 1: Linux/Ubuntu Setup (Recommended)

#### Machine 1 (Master):
**Step 1: Install MPI**
```bash
sudo apt-get update
sudo apt-get install openmpi-bin openmpi-common libopenmpi-dev
```

**Step 2: Setup SSH (Passwordless)**
```bash
# Generate SSH key (if not already done)
ssh-keygen -t rsa -b 4096

# Copy public key to Machine 2
ssh-copy-id username@machine2-ip
```

**Step 3: Test SSH Connection**
```bash
ssh username@machine2-ip
# Should login without password
exit
```

**Step 4: Create Hostfile**
Create a file named `hostfile` in the MergeSort directory:
```
machine1-hostname slots=2
machine2-hostname slots=2
```

Or using IP addresses:
```
192.168.1.10 slots=2
192.168.1.20 slots=2
```

**Step 5: Copy Program to Machine 2**
```bash
scp mpi_mergesort username@machine2-ip:~/
```

#### Machine 2 (Worker):
**Step 1: Install MPI** (same as Machine 1)
```bash
sudo apt-get update
sudo apt-get install openmpi-bin openmpi-common libopenmpi-dev
```

**Step 2: Verify Executable**
```bash
ls -l ~/mpi_mergesort
chmod +x ~/mpi_mergesort
```

---

### Option 2: Windows Setup (MS-MPI)

#### Both Machines:

**Step 1: Install MS-MPI**
Download and install from: https://learn.microsoft.com/en-us/message-passing-interface/microsoft-mpi

Install both:
- `msmpisetup.exe` (Runtime)
- `msmpisdk.msi` (SDK)

**Step 2: Configure Firewall**
Allow MPI through Windows Firewall:
```powershell
# Run as Administrator
New-NetFirewallRule -DisplayName "MPI" -Direction Inbound -Program "C:\Program Files\Microsoft MPI\Bin\mpiexec.exe" -Action Allow
```

**Step 3: Register Credentials**
On Machine 1:
```cmd
mpiexec -register
# Enter username and password when prompted
```

**Step 4: Test Connection**
```cmd
# From Machine 1, test connection to Machine 2
mpiexec -n 2 -hosts 2 machine1 1 machine2 1 hostname
```

---

## ▶️ Running Distributed MPI Program

### Linux/Mac:

**Using Hostfile:**
```bash
mpirun -np 4 --hostfile hostfile ./mpi_mergesort 1000000
```

**Using Host List:**
```bash
mpirun -np 4 --host machine1:2,machine2:2 ./mpi_mergesort 1000000
```

**Specifying Full Paths:**
```bash
mpirun -np 4 \
  --host machine1,machine2 \
  --prefix /usr/local \
  /path/to/mpi_mergesort 1000000
```

### Windows (MS-MPI):

**Basic Command:**
```cmd
mpiexec -n 4 -hosts 2 machine1 2 machine2 2 mpi_mergesort.exe 1000000
```

**With Full Path:**
```cmd
mpiexec -n 4 ^
  -hosts 2 machine1 2 machine2 2 ^
  C:\Path\To\mpi_mergesort.exe 1000000
```

**Using Environment:**
```cmd
set MSMPI_HOSTS=machine1:2,machine2:2
mpiexec -n 4 mpi_mergesort.exe 1000000
```

---

## 🧪 Verification

### Check Processor Names
The program will print the processor name for each process. You should see different machine names:

**Expected Output:**
```
=== MPI Parallel Merge Sort ===
Total Array Size: 1000000
Number of Processes: 4
Processor: machine1

Process 0 on machine1: Processing 250000 elements
Process 1 on machine1: Processing 250000 elements
Process 2 on machine2: Processing 250000 elements
Process 3 on machine2: Processing 250000 elements
```

✓ **Success**: You see both machine names  
✗ **Failure**: All processes show same machine name

---

## 🐛 Troubleshooting

### Problem: "Permission denied" or SSH fails
**Solution:**
```bash
# Verify SSH keys
ssh-copy-id -i ~/.ssh/id_rsa.pub username@machine2

# Check SSH agent
eval $(ssh-agent)
ssh-add ~/.ssh/id_rsa
```

### Problem: "Command not found on remote host"
**Solution:**
Add MPI to PATH on remote machine:
```bash
# Add to ~/.bashrc on Machine 2
export PATH=/usr/lib64/openmpi/bin:$PATH
export LD_LIBRARY_PATH=/usr/lib64/openmpi/lib:$LD_LIBRARY_PATH
```

### Problem: Processes all run on one machine
**Solution:**
- Verify hostfile syntax
- Check SSH connectivity: `ssh machine2 hostname`
- Use full hostnames or IP addresses
- Try `--host` instead of `--hostfile`

### Problem: Windows "Access Denied"
**Solution:**
```cmd
# Register with domain credentials
mpiexec -register -username DOMAIN\username

# Or use -delegate flag
mpiexec -delegate -n 4 -hosts 2 machine1 2 machine2 2 program.exe
```

### Problem: "No route to host"
**Solution:**
- Both machines must be on same network
- Check firewall settings on both machines
- Ping test: `ping machine2`
- Verify MPI ports are open (typically 5000-6000)

---

## 📊 Performance Testing

### Test Script for Distributed Execution:
```bash
#!/bin/bash
# distributed_test.sh

echo "Testing Distributed MPI Execution"
echo "=================================="

for processes in 2 4 8; do
    echo ""
    echo "Running with $processes processes across 2 machines..."
    mpirun -np $processes \
      --host machine1,machine2 \
      ./mpi_mergesort 1000000
    
    sleep 2
done
```

### Compare with Single Machine:
```bash
# Single machine
mpirun -np 4 ./mpi_mergesort 1000000

# Two machines
mpirun -np 4 --host machine1:2,machine2:2 ./mpi_mergesort 1000000
```

**Expected Observations:**
- Distributed version may be slightly slower due to network overhead
- Network communication adds latency
- Best for very large datasets

---

## 📋 Lab Submission Evidence

### Required Screenshots:

1. **Hostfile Configuration**
   ```bash
   cat hostfile
   ```

2. **Program Execution**
   - Show command used
   - Show output with processor names

3. **Verification of Two Machines**
   - Screenshot showing different processor names
   - Or use: `mpirun -np 4 --host m1,m2 ./mpi_mergesort 100000 | grep "Process.*on"`

4. **Performance Comparison**
   - Show execution time on single machine
   - Show execution time on two machines

---

## 📝 Report Questions

Answer these in your lab report:

1. **What overhead did you observe in distributed execution?**
   - Compare single vs. distributed machine times

2. **Why might distributed execution be slower for small datasets?**
   - Consider network latency vs. computation time

3. **At what array size would distributed execution be beneficial?**
   - When does computation outweigh communication?

4. **What network factors affect performance?**
   - Bandwidth, latency, packet loss

---

## 🌐 Network Configuration Tips

### Optimal Setup:
- **Wired connection** (not WiFi)
- **Gigabit Ethernet** minimum
- **Same subnet** (192.168.1.x)
- **Low latency** (<1ms ping time)

### Test Network Performance:
```bash
# Ping test
ping -c 100 machine2

# Bandwidth test (if iperf installed)
# On machine2:
iperf -s

# On machine1:
iperf -c machine2
```

---

## ✅ Success Checklist

- [ ] MPI installed on both machines
- [ ] SSH working without password (Linux)
- [ ] Program compiled and copied to both machines
- [ ] Hostfile created correctly
- [ ] Test run shows different processor names
- [ ] Performance data collected
- [ ] Screenshots taken for submission

---

## 🎯 Advanced: Running on 3+ Machines

For testing with more machines:

**Hostfile:**
```
machine1 slots=2
machine2 slots=2
machine3 slots=2
machine4 slots=2
```

**Run Command:**
```bash
mpirun -np 8 --hostfile hostfile ./mpi_mergesort 5000000
```

---

## 📚 Additional Resources

- [Open MPI Documentation](https://www.open-mpi.org/doc/)
- [MS-MPI Documentation](https://learn.microsoft.com/en-us/message-passing-interface/microsoft-mpi)
- [MPI Launcher Options](https://www.mpich.org/static/docs/latest/)

---

**Good luck with your distributed computing experiment! 🚀**
