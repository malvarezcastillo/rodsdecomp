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

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1035-1047
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.a = (local1.a + local1.aa) / 2
    local1.b = (local1.b + local1.bb) / 2
    local1.c = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  local function MoveCameraBetween2(unit1, unit2, duration) -- lines 1051-1063
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.a = (local1.a + local1.aa) / 2
    local1.b = (local1.b + local1.bb) / 2
    local1.c = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.a, local1.b + 0.02, local1.c + -0.25)
  end

  local function MoveCameraBetween3(unit1, unit2, unit3, duration) -- lines 1067-1221
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.aaa, local1.bbb, local1.ccc = GetUnitPos(unit3)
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
    local1.c = (local1.cz1 + local1.cz2) / 2
    MoveCamera(duration, local1.a, local1.b, local1.c - 0.1 + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1223-1229
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  DispExtraCharacter(false)
  local1.camera = GetCameraDist()
  OnGameFlag(4000)
  ChangeCameraDist(125)
  OnGameFlag(4000)
  LoadMesData("d0502.msg")
  local1.HEROINE = LoadUnit(20, 66)
  local1.NPC = LoadUnit(20, 12)
  local1.RUCIFY = LoadUnit(2, 1)
  SetEventMoveSpeedRate(0, 0.8)
  SetEventMoveSpeedRate(local1.HEROINE, 0.8)
  SetEventMoveSpeedRate(local1.RUCIFY, 0.8)
  SetUnitPos(0, 0.3876, 1.0029, -11.45)
  SetUnitPos(local1.HEROINE, 0.1, 1.0078, -11)
  SetUnitPos(local1.RUCIFY, -0.1, 1.0078, -11.65)
  SetUnitPos(local1.NPC, -1.12, 1.0066, -11.3)
  StartEmotion(local1.NPC, 22)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  RegistTalkInfoL("商人", "Merchant　", "Merchant　", local1.NPC)
  SetUnitDir(local1.NPC, 1)
  EventCameraMode()
  SetCameraPos(-0.31, 1.0029, -10.6409)
  Fadein(true, false, 60)
  MoveUnit(0, -0.5, 0, 1, true)
  MoveUnit(local1.HEROINE, -0.4, 0, 1, true)
  MoveUnit(local1.RUCIFY, -0.5, 0, 1.05, true)
  WaitMoveUnit(0)
  WaitMoveUnit(local1.HEROINE)
  WaitMoveUnit(local1.RUCIFY)
  WaitTime(0.5)
  SetUnitDir(0, 0)
  SetUnitDir(local1.HEROINE, 2)
  SetUnitDir(local1.RUCIFY, 1)
  WaitTime(0.5)
  SetMes(0)
  WaitMoveUnit(0)
  SetUnitDir(0, 0)
  WaitTime(1)
  ClearMes()
  SetMes(1)
  WaitTime(0.5)
  SetUnitDir(local1.HEROINE, 2)
  SetUnitMotion(local1.HEROINE, 6)
  WaitUnitMotion(local1.HEROINE)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  SetMes(2)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  SetUnitDir(0, 3)
  SetUnitDir(local1.HEROINE, 3)
  SetUnitDir(local1.RUCIFY, 3)
  StartEmotion(0, 1)
  StartEmotion(local1.HEROINE, 1)
  StartEmotion(local1.RUCIFY, 1)
  PlaySe(54)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  EndEmotion(0)
  EndEmotion(local1.HEROINE)
  EndEmotion(local1.RUCIFY)
  MoveCameraToUnit(local1.NPC, 30)
  WaitMoveCamera()
  WaitTime(1)
  MoveCameraBetween3(0, local1.HEROINE, local1.RUCIFY, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  SetUnitDir(0, 0)
  SetUnitDir(local1.HEROINE, 2)
  SetUnitDir(local1.RUCIFY, 1)
  SetMes(5)
  WaitTime(0.5)
  MoveCameraToUnit(local1.NPC, 30)
  SetMes(6)
  WaitTime(0.5)
  MoveCameraBetween3(0, local1.HEROINE, local1.RUCIFY, 30)
  SetUnitDir(0, 3)
  SetUnitDir(local1.HEROINE, 3)
  SetUnitDir(local1.RUCIFY, 3)
  WaitMoveCamera()
  EndEmotion(local1.NPC)
  SetMes(7)
  WaitTime(0.5)
  MoveCameraToUnit(local1.NPC, 50)
  MoveUnit(0, -0.75, 0, -0.5, true)
  MoveUnit(local1.RUCIFY, -0.5, 0, -0.15, true)
  WaitMoveUnit(0)
  WaitMoveUnit(local1.RUCIFY)
  SetUnitDir(0, 3)
  MoveCameraBetween3(0, local1.NPC, local1.RUCIFY, 30)
  WaitMoveCamera()
  SetMes(8)
  WaitTime(0.5)
  SetMes(9)
  WaitTime(0.5)
  SetUnitDir(0, 0)
  SetUnitDir(local1.RUCIFY, 2)
  StartAutoEmotion(0, 10, 1.5)
  WaitTime(1.8)
  SetMes(10)
  WaitTime(0.5)
  SetMes(11)
  WaitTime(0.5)
  MoveCameraToUnit(local1.HEROINE, 30)
  WaitMoveCamera()
  StartAutoEmotion(local1.HEROINE, 10, 1.5)
  WaitTime(1.8)
  SetMes(12)
  WaitTime(0.5)
  MoveCameraToUnit(0, 30)
  SetUnitDir(0, 1)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(13)
  WaitTime(0.5)
  MoveCameraToUnit(local1.HEROINE, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  StartAutoEmotion(local1.HEROINE, 10, 1.5)
  WaitTime(1.5)
  MoveCameraBetween3(0, local1.NPC, local1.RUCIFY, 30)
  SetUnitDir(0, 3)
  SetUnitDir(local1.RUCIFY, 3)
  WaitMoveCamera()
  SetMes(15)
  WaitTime(0.5)
  SetMes(16)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.NPC)
  local1.eff = CreateEffect(local1.x + 0.07, local1.y + 0.25, local1.z + 0.1, 2, 236)
  PlaySe(115, 60)
  WaitTime(0.5)
  StartAutoEmotion(0, 1, 1)
  PlaySe(54)
  WaitTime(0.5)
  SetMes(17)
  WaitTime(0.5)
  StartAutoEmotion(local1.RUCIFY, 0, 1, 96, true)
  WaitTime(0.5)
  SetMes(18)
  WaitTime(0.5)
  SetUnitDir(0, 0)
  SetMes(19)
  WaitTime(0.5)
  SetUnitDir(local1.RUCIFY, 2)
  SetMes(20)
  WaitTime(0.5)
  SetMes(21)
  WaitTime(0.5)
  SetMes(22)
  WaitTime(0.5)
  StartEmotion(0, 5)
  WaitTime(0.5)
  SetMes(23)
  EndEmotion(0)
  WaitTime(0.5)
  SetMes(24)
  WaitTime(0.5)
  StartAutoEmotion(local1.NPC, 22, 1)
  WaitTime(0.5)
  SetMes(25)
  WaitTime(0.5)
  EndEmotion(local1.NPC)
  StartEmotion(local1.RUCIFY, 6)
  PlaySe(547)
  WaitTime(1)
  EndEmotion(local1.RUCIFY)
  SetMes(26)
  WaitTime(0.5)
  StartAutoEmotion(0, 1, 1)
  PlaySe(54)
  WaitTime(1)
  SetMes(27)
  WaitTime(0.5)
  SetMes(28)
  WaitTime(0.5)
  SetMes(29)
  WaitTime(0.5)
  StartAutoEmotion(0, 10, 1.5)
  WaitTime(1.8)
  SetMes(30)
  WaitTime(0.5)
  MoveCameraToUnit(local1.HEROINE, 30)
  WaitMoveCamera()
  SetMes(31)
  WaitTime(0.5)
  MoveCameraBetween3(0, local1.NPC, local1.RUCIFY, 30)
  SetUnitDir(0, 3)
  SetUnitDir(local1.RUCIFY, 3)
  WaitMoveCamera()
  SetMes(32)
  WaitTime(0.5)
  MoveCameraToUnit(local1.HEROINE, 30)
  WaitMoveCamera()
  StartAutoEmotion(local1.HEROINE, 10, 1.5)
  WaitTime(1.8)
  SetMes(33)
  WaitTime(0.5)
  MoveCameraBetween3(0, local1.NPC, local1.RUCIFY, 30)
  SetUnitDir(0, 3)
  SetUnitDir(local1.RUCIFY, 2)
  WaitMoveCamera()
  SetMes(34)
  WaitTime(0.5)
  MoveCameraToUnit(local1.HEROINE, 30)
  WaitMoveCamera()
  StartAutoEmotion(local1.HEROINE, 10, 1.5)
  StopBgm(60)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  StartEmotion(0, 22)
  StartEmotion(local1.RUCIFY, 22)
  StartEmotion(local1.NPC, 22)
  MoveCameraBetween3(0, local1.NPC, local1.RUCIFY, 1)
  PlayBgm(2)
  Fadein(true, false, 60)
  PlaySe(538)
  WaitFade()
  AddItem(22, 5, 1)
  WaitTime(0.5)
  PlaySe(4, 127)
  SetMes(59)
  WaitTime(0.5)
  SetMes(36)
  WaitTime(0.5)
  SetMes(37)
  WaitTime(0.5)
  EndEmotion(0)
  EndEmotion(local1.RUCIFY)
  EndEmotion(local1.NPC)
  MoveCameraToUnit(local1.HEROINE, 50)
  MoveUnit(0, 0.5, 0, 0.3, true)
  MoveUnit(local1.RUCIFY, 0.4, 0, 0.5, true)
  WaitMoveCamera()
  WaitMoveUnit(0)
  WaitMoveUnit(local1.RUCIFY)
  MoveCameraBetween3(0, local1.HEROINE, local1.RUCIFY, 30)
  SetMes(38)
  WaitTime(0.5)
  StartAutoEmotion(local1.HEROINE, 10, 1.5)
  WaitTime(1.8)
  WaitTime(0.5)
  MoveUnit(local1.HEROINE, 0.5, 0, 1, true)
  WaitTime(0.5)
  StartAutoEmotion(0, 0, 1, 96, true)
  WaitTime(0.5)
  MoveUnit(0, 0.1, 0, 0.1, true)
  WaitTime(0.5)
  SetMes(40)
  WaitTime(0.5)
  StartAutoEmotion(0, 10, 1.5)
  WaitTime(1.8)
  SetUnitDir(0, 0)
  SetUnitDir(local1.RUCIFY, 2)
  SetMes(41)
  WaitTime(0.5)
  StartAutoEmotion(local1.RUCIFY, 5, 1)
  WaitTime(0.5)
  SetMes(42)
  WaitTime(0.5)
  StartAutoEmotion(0, 5, 1)
  WaitTime(0.5)
  SetMes(43)
  WaitTime(0.5)
  SetEventMoveSpeedRate(0, 1.3)
  SetEventMoveSpeedRate(local1.HEROINE, 1)
  SetEventMoveSpeedRate(local1.RUCIFY, 1.3)
  MoveUnit(0, 1, 0, 2, true)
  MoveUnit(local1.RUCIFY, 1, 0, 2, true)
  StopBgm(60)
  WaitTime(1)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.NPC)
  UnloadUnit(local1.HEROINE)
  UnloadUnit(local1.RUCIFY)
  DispExtraCharacter(false)
  ChangeMap(0, 7, 0)
  OnGameFlag(4000)
  ChangeCameraDist(120)
  OnGameFlag(4000)
  LoadMesData("d0502.msg")
  local1.HEROINE = LoadUnit(20, 66)
  local1.RUCIFY = LoadUnit(2, 1)
  SetEventMoveSpeedRate(0, 1)
  SetEventMoveSpeedRate(local1.HEROINE, 1)
  SetEventMoveSpeedRate(local1.RUCIFY, 1)
  SetUnitPos(0, 4.3, 1.0029, 9.6)
  SetUnitPos(local1.HEROINE, 1.5, 1.0078, 9.12)
  SetUnitPos(local1.RUCIFY, 4.5, 1.0078, 10.2)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  SetUnitDir(local1.HEROINE, 3)
  EventCameraMode()
  SetCameraPos(3.8, 1.0029, 10)
  Fadein(true, false, 60)
  MoveUnit(0, -0.7, 0, 0.5, true)
  MoveUnit(local1.RUCIFY, -0.5, 0, 0.4, true)
  WaitMoveUnit(0)
  WaitMoveUnit(local1.RUCIFY)
  WaitTime(0.5)
  SetMes(44)
  WaitTime(0.5)
  SetUnitDir(local1.RUCIFY, 3)
  StartAutoEmotion(local1.RUCIFY, 0, 1, 96, true)
  WaitTime(0.5)
  SetMes(45)
  WaitTime(0.5)
  MoveCameraToUnit(local1.HEROINE, 50)
  WaitMoveCamera()
  SetUnitDir(0, 3)
  WaitTime(1)
  MoveCameraBetween2(0, local1.RUCIFY, 50)
  SetMes(46)
  WaitTime(0.5)
  SetEventMoveSpeedRate(0, 1.2)
  SetEventMoveSpeedRate(local1.HEROINE, 1)
  SetEventMoveSpeedRate(local1.RUCIFY, 1.2)
  MoveUnit(0, 1.8, 1.0078, 9.2)
  MoveUnit(local1.RUCIFY, 2, 1.0078, 9.5)
  MoveCameraToUnit(local1.HEROINE, 80)
  WaitMoveCamera()
  WaitMoveUnit(0)
  WaitMoveUnit(local1.RUCIFY)
  MoveCameraBetween3(0, local1.HEROINE, local1.RUCIFY, 30)
  SetEventMoveSpeedRate(0, 1)
  SetEventMoveSpeedRate(local1.HEROINE, 1)
  SetEventMoveSpeedRate(local1.RUCIFY, 1)
  SetMes(47)
  WaitTime(0.5)
  StartAutoEmotion(local1.HEROINE, 0, 1, 96, true)
  WaitTime(0.5)
  SetUnitDir(local1.HEROINE, 1)
  SetMes(48)
  WaitTime(0.5)
  SetMes(49)
  WaitTime(0.5)
  SetMes(50)
  WaitTime(0.5)
  StartAutoEmotion(local1.HEROINE, 10, 1.5)
  WaitTime(1.8)
  SetMes(51)
  WaitTime(0.5)
  StartEmotion(local1.RUCIFY, 5)
  StartEmotion(0, 5)
  WaitTime(0.5)
  SetMes(52)
  WaitTime(0.5)
  EndEmotion(0)
  EndEmotion(local1.RUCIFY)
  StartAutoEmotion(local1.HEROINE, 10, 1.5)
  WaitTime(1.8)
  SetMes(53)
  WaitTime(0.5)
  StartEmotion(0, 5)
  WaitTime(0.5)
  SetMes(54)
  WaitTime(0.5)
  EndEmotion(0)
  StartEmotion(local1.RUCIFY, 15)
  WaitTime(0.5)
  SetMes(55)
  EndEmotion(local1.RUCIFY)
  WaitTime(0.5)
  SetMes(56)
  WaitTime(0.5)
  MoveUnit(local1.HEROINE, -1, 0, -2, true)
  WaitTime(0.5)
  MoveUnit(0, -0.1, 0, -0.1, true)
  SetMes(57)
  WaitTime(0.5)
  SetMes(58)
  WaitTime(0.5)
  SetEventMoveSpeedRate(0, 1.5)
  SetEventMoveSpeedRate(local1.HEROINE, 1)
  SetEventMoveSpeedRate(local1.RUCIFY, 1.5)
  MoveUnit(0, -1, 0, -2, true)
  WaitTime(0.1)
  MoveUnit(local1.RUCIFY, -1, 0, -2, true)
  WaitTime(1)
  StopBgm(60)
  Fadeout(true, false, 0, 60)
  WaitFade()
  SetEventMoveSpeedRate(0, 1)
  SetEventMoveSpeedRate(local1.HEROINE, 1)
  SetEventMoveSpeedRate(local1.RUCIFY, 1)
  UnloadUnit(local1.NPC)
  UnloadUnit(local1.HEROINE)
  UnloadUnit(local1.RUCIFY)
  UnloadMesData()
  OffGameFlag(4000)
  PartyIn(0, 0)
  CharCameraMode(0)
  ChangeCameraDist(local1.camera)
  OnGameFlag(23)
  ChangeMap(90, 0, 0)
end
