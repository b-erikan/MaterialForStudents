import pandas as pd
import matplotlib.pyplot as plt
import numpy as np


# =========================
# LOAD DATA
# =========================
file_path = "controller_log.csv"
df = pd.read_csv(file_path)
t = df["idx"].values if "idx" in df.columns else np.arange(len(df))

# =========================
# DASHBOARD SETUP
# =========================
fig = plt.figure(figsize=(16, 10), constrained_layout=True)
gs = fig.add_gridspec(3, 3)

# --- 1. TRAJECTORY & MPC HORIZONS ---
ax_traj = fig.add_subplot(gs[0:2, 0:2])
ax_traj.plot(df["px"], df["py"], 'b-', label='Actual Path', alpha=0.5, linewidth=2)

# Add Heading Arrows (Quivers)
skip = max(1, len(df)//15)
ax_traj.quiver(df["px"][::skip], df["py"][::skip], 
               np.cos(df["theta"][::skip]), np.sin(df["theta"][::skip]), 
               color='red', scale=25, width=0.005, label='Heading')

# Plot MPC Horizons at specific intervals (Snapshot of predictions)
px_cols = sorted([col for col in df.columns if col.startswith("pred_px_")], key=lambda x: int(x.split('_')[-1]))
py_cols = sorted([col for col in df.columns if col.startswith("pred_py_")], key=lambda x: int(x.split('_')[-1]))

for i in range(0, len(df), len(df)//5):
    if px_cols and py_cols:
        ax_traj.plot(df.loc[i, px_cols], df.loc[i, py_cols], 'g--', alpha=0.6, linewidth=1)

ax_traj.set_title("Robot Trajectory & MPC Look-ahead", fontsize=14)
ax_traj.set_xlabel("X [m]")
ax_traj.set_ylabel("Y [m]")
ax_traj.legend(loc='upper left')
ax_traj.grid(True, linestyle='--', alpha=0.6)
ax_traj.axis('equal')

# --- 2. VELOCITY TRACKING (X & Y) ---
ax_v = fig.add_subplot(gs[0, 2])
ax_v.plot(t, df["cmd_vx"], 'r--', label='Cmd Vx', alpha=0.6)
ax_v.plot(t, df["vx"], 'r-', label='Actual Vx')
ax_v.plot(t, df["cmd_vy"], 'g--', label='Cmd Vy', alpha=0.6)
ax_v.plot(t, df["vy"], 'g-', label='Actual Vy')
ax_v.set_title("Velocity Tracking Performance")
ax_v.legend(fontsize='small', ncol=2)
ax_v.grid(True)

# --- 3. ANGULAR VELOCITY ---
ax_w = fig.add_subplot(gs[1, 2])
ax_w.plot(t, df["cmd_wz"], 'k--', label='Cmd Wz', alpha=0.6)
ax_w.plot(t, df["wz"], 'k-', label='Actual Wz')
ax_w.set_title("Angular Velocity ($w_z$)")
ax_w.legend(fontsize='small')
ax_w.grid(True)

# --- 4. MPC CONTROL EFFORT (u0) ---
ax_u = fig.add_subplot(gs[2, 0])
ax_u.step(t, df["pred_u_vx_0"], label='$u_{vx}$', where='post')
ax_u.step(t, df["pred_u_vy_0"], label='$u_{vy}$', where='post')
ax_u.set_title("First Control Action ($u_0$)")
ax_u.set_xlabel("Time Step")
ax_u.legend()
ax_u.grid(True)

# --- 5. TRACKING ERROR MAGNITUDE ---
ax_err = fig.add_subplot(gs[2, 1])
v_err = np.sqrt((df["cmd_vx"] - df["vx"])**2 + (df["cmd_vy"] - df["vy"])**2)
ax_err.fill_between(t, v_err, color='orange', alpha=0.3, label='Vel Error')
ax_err.plot(t, v_err, color='darkorange', linewidth=1)
ax_err.set_title("Velocity Tracking Error")
ax_err.set_xlabel("Time Step")
ax_err.grid(True)

# --- 6. HEADING EVOLUTION ---
ax_th = fig.add_subplot(gs[2, 2])
ax_th.plot(t, df["theta"], color='purple')
ax_th.set_title("Heading $\\theta$ (rad)")
ax_th.set_xlabel("Time Step")
ax_th.grid(True)

plt.show()
