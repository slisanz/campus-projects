# Maze Solver - Left Wall Following (Dengan Penanganan Jalan Buntu)

SPEED = 2.0
TURN_SPEED = 3.0                 # kecepatan putar kanan (di tempat)
SIDE_TARGET = 0.30
KP = 6.0
FRONT_LIMIT = 0.30                # batas deteksi halangan depan
LEFT_LIMIT = 0.50                 # batas "ada dinding kiri"
MAX_SPEED = 3.5
MIN_SPEED = -2.5
TURN_AROUND_DURATION = 2.0        # durasi putar balik 180 derajat (detik)

# State definitions
STATE_FOLLOW = 0
STATE_TURN_RIGHT = 1
STATE_BACKUP = 2
STATE_TURN_AROUND = 3

# Global variables
state = STATE_FOLLOW
turn_start_time = 0
backup_start_time = 0
turn_around_start_time = 0

def readSensor(h):
    res, dist, pt, obj, n = sim.readProximitySensor(h)
    if res > 0:
        return True, dist
    return False, 99

def sysCall_init():
    global sim, left_motor, right_motor, s_front, s_left, s_left_f
    global state, turn_start_time, backup_start_time, turn_around_start_time

    sim = require('sim')
    left_motor = sim.getObject('/left_joint')
    right_motor = sim.getObject('/right_joint')
    s_front = sim.getObject('/prox_front')
    s_left = sim.getObject('/prox_left_side')
    s_left_f = sim.getObject('/prox_left_front')

    state = STATE_FOLLOW
    turn_start_time = 0
    backup_start_time = 0
    turn_around_start_time = 0

def sysCall_actuation():
    global state, turn_start_time, backup_start_time, turn_around_start_time

    # Baca sensor
    f_det, f_dist = readSensor(s_front)
    l_det, l_dist = readSensor(s_left)
    lf_det, lf_dist = readSensor(s_left_f)

    # Gabung sensor kiri: ambil jarak terkecil dari sensor yang mendeteksi
    leftDist = 99
    if l_det and lf_det:
        leftDist = min(l_dist, lf_dist)
    elif l_det:
        leftDist = l_dist
    elif lf_det:
        leftDist = lf_dist

    t = sim.getSimulationTime()
    vL, vR = 0, 0

    if state == STATE_FOLLOW:
        # 1. Halangan di depan
        if f_dist < FRONT_LIMIT:
            # Periksa apakah ini jalan buntu (dinding kiri juga dekat)
            if leftDist < LEFT_LIMIT:   # threshold bisa disesuaikan, misal 0.4
                # Jalan buntu -> putar balik 180 derajat
                state = STATE_TURN_AROUND
                turn_around_start_time = t
                vL = TURN_SPEED
                vR = -TURN_SPEED
            else:
                # Halangan biasa, belok kanan
                if f_dist < 0.15:        # terlalu dekat, mundur dulu
                    state = STATE_BACKUP
                    backup_start_time = t
                    vL = -SPEED * 0.8
                    vR = -SPEED * 0.8
                else:
                    state = STATE_TURN_RIGHT
                    turn_start_time = t
                    vL = TURN_SPEED
                    vR = -TURN_SPEED
        else:
            # 2. Tidak ada dinding kiri (terlalu jauh)
            if leftDist > LEFT_LIMIT:
                # Belok kiri tajam untuk mencari dinding
                vL = SPEED * 0.2
                vR = SPEED * 1.5
            else:
                # 3. Ikuti dinding dengan koreksi proporsional
                error = SIDE_TARGET - leftDist
                corr = KP * error
                vL = SPEED + corr
                vR = SPEED - corr

    elif state == STATE_TURN_RIGHT:
        # Putar kanan di tempat
        vL = TURN_SPEED
        vR = -TURN_SPEED

        # Kondisi keluar: dinding kiri terdeteksi atau depan sudah aman
        if (t - turn_start_time) > 0.3:
            if leftDist <= LEFT_LIMIT + 0.1:
                state = STATE_FOLLOW
            elif f_dist > FRONT_LIMIT * 1.2:
                state = STATE_FOLLOW

        # Timeout keamanan
        if (t - turn_start_time) > 3.0:
            state = STATE_FOLLOW

    elif state == STATE_BACKUP:
        # Mundur lurus sebentar
        vL = -SPEED * 0.8
        vR = -SPEED * 0.8
        if (t - backup_start_time) > 0.3:
            state = STATE_TURN_RIGHT
            turn_start_time = t
            vL = TURN_SPEED
            vR = -TURN_SPEED

    elif state == STATE_TURN_AROUND:
        # Putar balik 180 derajat (terus berputar sampai durasi tercapai)
        vL = TURN_SPEED
        vR = -TURN_SPEED
        if (t - turn_around_start_time) > TURN_AROUND_DURATION:
            state = STATE_FOLLOW

    # Batasi kecepatan
    vL = max(MIN_SPEED, min(MAX_SPEED, vL))
    vR = max(MIN_SPEED, min(MAX_SPEED, vR))

    sim.setJointTargetVelocity(left_motor, vL)
    sim.setJointTargetVelocity(right_motor, vR)