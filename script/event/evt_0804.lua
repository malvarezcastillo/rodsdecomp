do
  local local1 = {}
  local1.x, local1.y, local1.z = 0

  local function JumpUnit(unit, height) -- lines 1001-1023
    local1.t = {
      0.1,
      0.09,
      0.08,
      0.07,
      0.06,
      0.05,
      0.04,
      0.03,
      0.02,
      0.01,
      0,
      -0.01,
      -0.02,
      -0.03,
      -0.04,
      -0.05,
      -0.06,
      -0.07,
      -0.08,
      -0.09,
      -0.1
    }
    local1.cnt = 1
    local1.py = 0
    local1.jx, local1.jy, local1.jz = GetUnitOffset(unit)
    while local1.cnt < 22 do
      local1.py = local1.py + local1.t[local1.cnt] * 0.5 * height
      SetUnitOffset(unit, local1.jx, local1.jy + local1.py, local1.jz)
      local1.cnt = local1.cnt + 1
      WaitFrame(1)
    end
  end

  local function MoveCameraToUnit(unit, duration) -- lines 1027-1031
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  local function local4(arg5, arg6, arg7) -- lines 1035-1047
    local1.a, local1.b, local1.c = GetUnitPos(arg5)
    local1.aa, local1.bb, local1.cc = GetUnitPos(arg6)
    local1.a = (local1.a + local1.aa) / 2
    local1.b = (local1.b + local1.bb) / 2
    local1.c = (local1.c - 0.2 + local1.cc) / 2
    MoveCamera(arg7, local1.a, local1.b, local1.c + -0.25)
  end

  local function local5(arg8, arg9, arg10, arg11) -- lines 1051-1205
    local1.a, local1.b, local1.c = GetUnitPos(arg8)
    local1.aa, local1.bb, local1.cc = GetUnitPos(arg9)
    local1.aaa, local1.bbb, local1.ccc = GetUnitPos(arg10)
    if local1.a > local1.aa then
      if local1.a > local1.aaa then
        local1.ax1 = local1.a
      else
        local1.ax1 = local1.aaa
      end
    elseif local1.aaa > local1.aa then
      local1.ax1 = local1.aaa
    else
      local1.ax1 = local1.aa
    end
    if local1.a < local1.aa then
      if local1.a < local1.aaa then
        local1.ax2 = local1.a
      else
        local1.ax2 = local1.aaa
      end
    elseif local1.aaa < local1.aa then
      local1.ax2 = local1.aaa
    else
      local1.ax2 = local1.aa
    end
    if local1.b > local1.bb then
      if local1.b > local1.bbb then
        local1.by1 = local1.b
      else
        local1.by1 = local1.bbb
      end
    elseif local1.bbb > local1.bb then
      local1.by1 = local1.bbb
    else
      local1.by1 = local1.bb
    end
    if local1.b < local1.bb then
      if local1.b < local1.bbb then
        local1.by2 = local1.b
      else
        local1.by2 = local1.bbb
      end
    elseif local1.bbb < local1.bb then
      local1.by2 = local1.bbb
    else
      local1.by2 = local1.bb
    end
    if local1.c > local1.cc then
      if local1.c > local1.ccc then
        local1.cz1 = local1.c
      else
        local1.cz1 = local1.ccc
      end
    elseif local1.ccc > local1.cc then
      local1.cz1 = local1.ccc
    else
      local1.cz1 = local1.cc
    end
    if local1.c < local1.cc then
      if local1.c < local1.ccc then
        local1.cz2 = local1.c
      else
        local1.cz2 = local1.ccc
      end
    elseif local1.ccc < local1.cc then
      local1.cz2 = local1.ccc
    else
      local1.cz2 = local1.cc
    end
    local1.a = (local1.ax1 + local1.ax2) / 2
    local1.b = (local1.by1 + local1.by2) / 2
    local1.c = (local1.cz1 - 0.2 + local1.cz2) / 2
    MoveCamera(arg11, local1.a, local1.b, local1.c + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1207-1213
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  local function PlacePartyNearHero() -- lines 1217-1279
    Pass()
    local1.PT1 = GetChrType(1)
    local1.PT2 = GetChrType(2)
    local1.x, local1.y, local1.z = GetUnitPos(0)
    local1.dir = GetUnitDir(0)
    if local1.dir == 6 then
      local1.dir = 1
    end
    if local1.dir == 4 then
      local1.dir = 2
    end
    if local1.dir == 7 then
      local1.dir = 0
    end
    if local1.dir == 5 then
      local1.dir = 0
    end
    if local1.PT1 ~= -1 then
      local1.P1t = {
        0.2,
        -0.3,
        -0.2,
        -0.3,
        -0.2,
        0.3,
        0.2,
        0.3
      }
      SetUnitPos(1, local1.x + local1.P1t[local1.dir * 2 + 1], local1.y, local1.z + local1.P1t[local1.dir * 2 + 2])
      SetUnitDir(1, local1.dir)
    end
    if local1.PT2 ~= -1 then
      local1.P2t = {
        0.4,
        -0.15,
        -0.4,
        -0.15,
        -0.4,
        0.15,
        0.4,
        0.15
      }
      SetUnitPos(2, local1.x + local1.P2t[local1.dir * 2 + 1], local1.y, local1.z + local1.P2t[local1.dir * 2 + 2])
      SetUnitDir(2, local1.dir)
    end
  end

  Fadeout(true, true, 0, 60)
  WaitFade()
  OnGameFlag(4001)
  OnGameFlag(4004)
  OnGameFlag(4000)
  OnGameFlag(4006)
  OnGameFlag(4007)
  local1.camera = GetCameraDist()
  DeleteAllEnemy()
  ChangeCameraDist(120, 1)
  WaitTime(0.1)
  LoadMesData("d0804.msg")
  HideParty(1, true)
  HideParty(2, true)
  local1.HIROINE = LoadUnit(20, 66)
  local1.VISERUK = LoadUnit(3, 1)
  local1.LICIRU = LoadUnit(4, 19)
  local1.NPC = LoadUnit(20, 46)
  local1.NPC_BUKA1 = LoadUnit(20, 48)
  local1.NPC_BUKA2 = LoadUnit(20, 48)
  local1.ARUMA = LoadUnit(21, 9, 9, 3)
  SetUnitPos(0, -0.46, 0.5081, -10)
  SetUnitPos(local1.VISERUK, -0.74, 0.5081, -9.9)
  SetUnitPos(local1.LICIRU, -0.5, 0.5081, -9.5)
  SetUnitPos(local1.HIROINE, 0.9, 0.5081, -10.7)
  SetUnitPos(local1.NPC, 1.17, 0.5081, -10.1)
  SetUnitPos(local1.ARUMA, 5, 5, 5)
  SetUnitPos(local1.NPC_BUKA1, 2.834, 0.5078, -11.78)
  SetUnitPos(local1.NPC_BUKA2, 2.634, 0.5078, -12.18)
  SetUnitDir(0, 3)
  SetUnitDir(local1.VISERUK, 3)
  SetUnitDir(local1.LICIRU, 3)
  SetUnitDir(local1.HIROINE, 1)
  SetUnitDir(local1.NPC, 3)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HIROINE)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  RegistTalkInfoL("ヴィセルク ", "Viselc　", "Viselc　", local1.VISERUK)
  RegistTalkInfoL("ゲイルズ ", "Gales　", "Gales　", local1.NPC)
  RegistTalkInfoL("部下", "Subordinate　", "Subordinate　", local1.NPC_BUKA1)
  CharCameraMode(0)
  Fadein(true, false, 60)
  MoveUnit(0, 0.5, 0, -0.3, true)
  MoveUnit(local1.VISERUK, 0.5, 0, -0.3, true)
  MoveUnit(local1.LICIRU, 0.5, 0, -0.3, true)
  WaitFade()
  WaitMoveUnit(0)
  WaitMoveUnit(local1.VISERUK)
  WaitMoveUnit(local1.LICIRU)
  WaitTime(0.5)
  SetMes(0)
  SetCameraToUnit(0)
  local4(local1.HIROINE, local1.NPC, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  SetUnitDir(local1.HIROINE, 0)
  SetUnitDir(local1.NPC, 0)
  StartEmotion(local1.HIROINE, 0, 96, true)
  WaitTime(1)
  EndEmotion(local1.HIROINE)
  WaitTime(0.5)
  SetMes(1)
  local5(0, local1.VISERUK, local1.LICIRU, 30)
  WaitMoveCamera()
  MoveUnit(0, 0.1, 0, -0.1, true)
  WaitTime(0.5)
  SetMes(2)
  local4(local1.HIROINE, local1.NPC, 30)
  WaitMoveCamera()
  StartEmotion(local1.HIROINE, 1)
  WaitTime(1)
  EndEmotion(local1.HIROINE)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  MoveUnit(local1.NPC, -0.4, 0, -0.3, true)
  WaitMoveUnit(local1.NPC)
  SetUnitDir(local1.NPC, 0)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  SetMes(6)
  local5(0, local1.VISERUK, local1.LICIRU, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(7)
  local4(local1.HIROINE, local1.NPC, 30)
  WaitMoveCamera()
  StartEmotion(local1.HIROINE, 1)
  WaitTime(1)
  EndEmotion(local1.HIROINE)
  WaitTime(0.5)
  SetMes(8)
  local5(0, local1.VISERUK, local1.LICIRU, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(9)
  local4(local1.HIROINE, local1.NPC, 30)
  WaitMoveCamera()
  StartEmotion(local1.HIROINE, 0, 96, true)
  WaitTime(1)
  EndEmotion(local1.HIROINE)
  WaitTime(0.5)
  SetMes(10)
  StartEmotion(local1.NPC, 10)
  WaitTime(1.5)
  EndEmotion(local1.NPC)
  WaitTime(0.5)
  SetMes(11)
  WaitTime(0.5)
  SetUnitDir(local1.NPC, 2)
  WaitTime(0.5)
  SetUnitDir(local1.NPC, 0)
  SetMes(12)
  local5(0, local1.VISERUK, local1.LICIRU, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(13)
  local4(local1.HIROINE, local1.NPC, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(14)
  StartEmotion(local1.HIROINE, 0, 96, true)
  WaitTime(1)
  EndEmotion(local1.HIROINE)
  WaitTime(0.5)
  SetMes(15)
  local5(0, local1.VISERUK, local1.LICIRU, 30)
  WaitMoveCamera()
  MoveUnit(local1.VISERUK, 0.1, 0, -0.1, true)
  WaitTime(0.5)
  SetMes(16)
  local4(local1.HIROINE, local1.NPC, 30)
  WaitMoveCamera()
  SetUnitDir(local1.NPC, 2)
  WaitTime(0.5)
  SetMes(17)
  local5(0, local1.VISERUK, local1.LICIRU, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(18)
  local4(local1.HIROINE, local1.NPC, 30)
  WaitMoveCamera()
  SetUnitDir(local1.NPC, 0)
  WaitTime(0.5)
  SetMes(19)
  WaitTime(0.5)
  SetMes(20)
  WaitTime(0.5)
  SetMes(21)
  local5(0, local1.VISERUK, local1.LICIRU, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(22)
  local4(local1.HIROINE, local1.NPC, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  SetUnitMotion(local1.HIROINE, 0)
  SetUnitFixMotionFlag(local1.HIROINE, false)
  local1.x, local1.y, local1.z = GetUnitPos(local1.HIROINE)
  local1.cnt = 20
  while local1.cnt > 0 do
    local1.x = local1.x + 0.005
    local1.z = local1.z - 0.005
    SetUnitPos(local1.HIROINE, local1.x, local1.y, local1.z)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  SetUnitMotion(local1.HIROINE, 1)
  SetUnitFixMotionFlag(local1.HIROINE, false)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(23)
  SetUnitDir(local1.NPC, 2)
  WaitTime(0.5)
  SetMes(24)
  WaitTime(0.5)
  SetUnitMotion(local1.HIROINE, 3)
  SetUnitFixMotionFlag(local1.HIROINE, false)
  SetMes(25)
  WaitTime(0.5)
  local5(0, local1.VISERUK, local1.LICIRU, 30)
  WaitMoveCamera()
  SetMes(26)
  local4(local1.HIROINE, local1.NPC, 30)
  WaitMoveCamera()
  ClearTalkInfo()
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HIROINE)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  RegistTalkInfoL("ヴィセルク ", "Viselc　", "Viselc　", local1.VISERUK)
  RegistTalkInfoL("？？？ ", "???　", "???　", local1.NPC)
  RegistTalkInfoL("部下", "Subordinate　", "Subordinate　", local1.NPC_BUKA1)
  StartEmotion(local1.NPC, 1)
  WaitTime(1)
  EndEmotion(local1.NPC)
  SetUnitDir(local1.NPC, 0)
  WaitTime(0.5)
  SetMes(27)
  WaitTime(0.5)
  SetMes(28)
  local5(0, local1.VISERUK, local1.LICIRU, 30)
  WaitMoveCamera()
  StartEmotion(0, 1)
  WaitTime(1)
  EndEmotion(0)
  SetMes(29)
  local4(local1.HIROINE, local1.NPC, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(30)
  local5(0, local1.VISERUK, local1.LICIRU, 30)
  WaitMoveCamera()
  MoveUnit(local1.LICIRU, 0.1, 0, -0.1, true)
  StartEmotion(local1.LICIRU, 1)
  WaitTime(1)
  EndEmotion(local1.LICIRU)
  WaitTime(0.5)
  SetMes(31)
  local4(local1.HIROINE, local1.NPC, 30)
  WaitMoveCamera()
  local1.x1, local1.y1, local1.z1 = GetUnitPos(local1.NPC)
  local1.EFF1 = CreateEffect(local1.x1, local1.y1 + 0.05, local1.z1, 2, 243, false, 1.5)
  WaitTime(0.5)
  PlaySe(527)
  WaitTime(1)
  UnloadUnit(local1.NPC)
  SetUnitPos(local1.ARUMA, local1.x1, local1.y1, local1.z1)
  WaitTime(1)
  local5(0, local1.VISERUK, local1.LICIRU, 30)
  WaitMoveCamera()
  StartEmotion(0, 0, 96, true)
  StartEmotion(local1.VISERUK, 0)
  StartEmotion(local1.LICIRU, 0)
  WaitTime(1)
  EndEmotion(0)
  EndEmotion(local1.VISERUK)
  EndEmotion(local1.LICIRU)
  WaitTime(0.5)
  ClearTalkInfo()
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HIROINE)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  RegistTalkInfoL("ヴィセルク ", "Viselc　", "Viselc　", local1.VISERUK)
  RegistTalkInfoL("？？？ ", "???　", "???　", local1.ARUMA)
  RegistTalkInfoL("部下", "Subordinate　", "Subordinate　", local1.NPC_BUKA1)
  local4(local1.HIROINE, local1.ARUMA, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(32)
  local5(0, local1.VISERUK, local1.LICIRU, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(33)
  WaitTime(0.5)
  SetMes(34)
  WaitTime(0.5)
  local4(local1.HIROINE, local1.ARUMA, 30)
  WaitMoveCamera()
  ClearTalkInfo()
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HIROINE)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  RegistTalkInfoL("ヴィセルク ", "Viselc　", "Viselc　", local1.VISERUK)
  RegistTalkInfoL("アルマ ", "Arma　", "Arma　", local1.ARUMA)
  RegistTalkInfoL("部下", "Subordinate　", "Subordinate　", local1.NPC_BUKA1)
  SetMes(35)
  WaitTime(0.5)
  SetUnitDir(local1.ARUMA, 2)
  SetUnitPos(local1.NPC_BUKA1, 1.7, 0.5081, -9.7)
  SetUnitPos(local1.NPC_BUKA2, 1.5, 0.5081, -9.5)
  MoveUnit(local1.NPC_BUKA1, -0.5, 0, -0.6, true)
  WaitTime(0.2)
  MoveUnit(local1.NPC_BUKA2, -0.5, 0, -0.6, true)
  WaitMoveUnit(local1.NPC_BUKA1)
  WaitMoveUnit(local1.NPC_BUKA2)
  SetMes(36)
  WaitTime(0.5)
  SetMes(37)
  local5(0, local1.VISERUK, local1.LICIRU, 30)
  WaitMoveCamera()
  StartEmotion(local1.VISERUK, 0, 96, true)
  WaitTime(1)
  EndEmotion(local1.VISERUK)
  WaitTime(0.5)
  SetMes(38)
  local4(local1.HIROINE, local1.ARUMA, 30)
  WaitMoveCamera()
  MoveUnit(local1.HIROINE, -0.1, 0, 0.1, true)
  WaitMoveUnit(local1.HIROINE)
  WaitTime(0.5)
  SetMes(39)
  local5(0, local1.VISERUK, local1.LICIRU, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(40)
  MoveUnit(0, 0.1, 0, -0.1, true)
  SetUnitDir(local1.ARUMA, 0)
  local4(0, local1.ARUMA, 30)
  WaitMoveCamera()
  SetUnitMotion(local1.ARUMA, 3)
  SetUnitFixMotionFlag(local1.ARUMA, false)
  WaitTime(0.5)
  local1.EFF2 = CreateEffect(local1.x1 - 0.3, local1.y1, local1.z1 + 0.2, 2, 2, false, 1)
  local1.EFF3 = CreateEffect(local1.x1 - 0.4, local1.y1, local1.z1, 2, 2, false, 1)
  local1.EFF4 = CreateEffect(local1.x1 - 0.5, local1.y1, local1.z1 - 0.2, 2, 2, false, 1)
  local1.EFF5 = CreateEffect(local1.x1 - 0.6, local1.y1, local1.z1 - 0.4, 2, 2, false, 1)
  PlaySe(131)
  WaitTime(0.5)
  StartAutoEmotion(0, 0, 1, 96, true)
  SetUnitMotion(0, 0)
  SetUnitFixMotionFlag(0, false)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  local1.cnt = 20
  while local1.cnt > 0 do
    local1.x = local1.x - 0.005
    local1.z = local1.z + 0.005
    SetUnitPos(0, local1.x, local1.y, local1.z)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  SetUnitMotion(0, 1)
  SetUnitFixMotionFlag(0, false)
  WaitTime(0.5)
  local4(local1.HIROINE, local1.ARUMA, 30)
  WaitMoveCamera()
  SetUnitDir(local1.ARUMA, 1)
  WaitTime(0.5)
  SetMes(41)
  WaitTime(0.5)
  SetMes(42)
  MoveUnit(local1.NPC_BUKA1, -0.2, 0, -0.2, true)
  WaitMoveUnit(local1.NPC_BUKA1)
  WaitTime(0.5)
  MoveUnit(local1.NPC_BUKA1, 0.2, 0, 0.2, true)
  WaitMoveUnit(local1.NPC_BUKA1)
  MoveUnit(local1.HIROINE, 0.2, 0, 0.2, true)
  WaitMoveUnit(local1.HIROINE)
  WaitTime(0.5)
  MoveUnit(local1.HIROINE, -0.15, 0, 0.05, true)
  WaitMoveUnit(local1.HIROINE)
  WaitTime(0.5)
  SetMes(43)
  MoveUnit(local1.NPC_BUKA1, -0.1, 0, -0.1, true)
  WaitMoveUnit(local1.NPC_BUKA1)
  WaitTime(0.5)
  MoveUnit(local1.NPC_BUKA1, 2, 0, 0.7, true)
  WaitTime(0.2)
  MoveUnit(local1.HIROINE, 2, 0, 0.9, true)
  WaitTime(0.5)
  MoveCameraToUnit(local1.HIROINE, 30)
  WaitMoveCamera()
  DeleteEffect(local1.EFF2)
  DeleteEffect(local1.EFF3)
  DeleteEffect(local1.EFF4)
  DeleteEffect(local1.EFF5)
  WaitTime(1)
  UnloadUnit(local1.HIROINE)
  UnloadUnit(local1.NPC_BUKA1)
  MoveCameraToUnit(local1.ARUMA, 30)
  WaitMoveCamera()
  SetUnitDir(local1.ARUMA, 0)
  WaitTime(0.5)
  SetMes(55)
  local5(0, local1.VISERUK, local1.LICIRU, 30)
  WaitMoveCamera()
  MoveUnit(local1.LICIRU, 0.1, 0, -0.1, true)
  WaitTime(0.5)
  SetMes(44)
  local4(0, local1.ARUMA, 30)
  WaitMoveCamera()
  MoveUnit(local1.ARUMA, -0.2, 0, 0, true)
  WaitTime(0.5)
  SetMes(45)
  WaitTime(0.5)
  SetMes(46)
  WaitTime(0.5)
  local5(local1.LICIRU, local1.VISERUK, local1.ARUMA, 30)
  WaitMoveCamera()
  SetMes(47)
  WaitTime(0.5)
  MoveUnit(local1.NPC_BUKA2, -0.5, 0, 0, true)
  SetMes(48)
  WaitTime(0.5)
  StopBgm(90)
  local1.x2, local1.y2, local1.z2 = GetUnitPos(local1.NPC_BUKA2)
  local1.EFF1 = CreateEffect(local1.x2, local1.y2 + 0.05, local1.z2, 2, 243, false, 1.5)
  WaitTime(0.5)
  PlaySe(527)
  WaitTime(1)
  UnloadUnit(local1.NPC_BUKA2)
  local1.NPC_BUKA2 = LoadUnit(19, 55)
  SetUnitScriptFile(local1.NPC_BUKA2, "/script/event/evt_0805.lbn")
  SetUnitPos(local1.NPC_BUKA2, local1.x2, local1.y2, local1.z2)
  WaitTime(0.5)
  PlayBgm(27, 0)
  SetBgmVolume(127, 90)
  SetFieldBgmNo(27)
  StartEmotion(0, 0, 96, true)
  StartEmotion(local1.VISERUK, 0)
  StartEmotion(local1.LICIRU, 0)
  SetUnitMotion(local1.LICIRU, 0)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  local1.x, local1.y, local1.z = GetUnitPos(local1.LICIRU)
  local1.cnt = 20
  while local1.cnt > 0 do
    local1.x = local1.x - 0.005
    local1.z = local1.z + 0.005
    SetUnitPos(local1.LICIRU, local1.x, local1.y, local1.z)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  SetUnitMotion(local1.LICIRU, 1)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  WaitTime(0.5)
  EndEmotion(0)
  EndEmotion(local1.VISERUK)
  EndEmotion(local1.LICIRU)
  SetMes(49)
  WaitTime(0.5)
  SetMes(50)
  WaitTime(0.5)
  SetMes(51)
  WaitTime(0.5)
  MoveUnit(local1.ARUMA, 2, 0, 1, true)
  WaitTime(0.5)
  MoveUnit(0, 0.1, 0, 0.1, true)
  SetUnitDir(local1.VISERUK, 1)
  SetMes(52)
  WaitTime(0.5)
  local5(local1.LICIRU, local1.VISERUK, local1.NPC_BUKA2, 30)
  WaitMoveCamera()
  SetUnitMotion(local1.VISERUK, 2)
  SetUnitFixMotionFlag(local1.VISERUK, false)
  SetMes(53)
  WaitTime(0.5)
  SetMes(54)
  WaitTime(0.5)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  WaitTime(0.5)
  SetUnitMotion(local1.LICIRU, 2)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.LICIRU)
  UnloadUnit(local1.VISERUK)
  UnloadUnit(local1.ARUMA)
  HideParty(1, false)
  HideParty(2, false)
  SetUnitPos(local1.NPC_BUKA2, local1.x2 + 1, local1.y2, local1.z2 - 0.2)
  UnloadMesData()
  OnGameFlag(25)
  local1.dir = GetUnitDir(0)
  PartyIn(0, 0)
  SetUnitDir(0, local1.dir)
  PlacePartyNearHero()
  CharCameraMode(0)
  ChangeCameraDist(local1.camera)
  Fadein(true, true, 60)
  WaitFade()
  OffGameFlag(4000)
end
