if GetJob(0) == 0 then
  OnGameFlag(2116)
elseif GetJob(0) == 1 then
  OnGameFlag(2117)
elseif GetJob(0) == 2 then
  OnGameFlag(2118)
elseif GetJob(0) == 3 then
  OnGameFlag(2119)
elseif GetJob(0) == 4 then
  OnGameFlag(2120)
elseif GetJob(0) == 5 then
  OnGameFlag(2121)
elseif GetJob(0) == 6 then
  OnGameFlag(2122)
elseif GetJob(0) == 7 then
  OnGameFlag(2123)
elseif GetJob(0) == 8 then
  OnGameFlag(2124)
elseif GetJob(0) == 9 then
  OnGameFlag(2125)
elseif GetJob(0) == 10 then
  OnGameFlag(2126)
elseif GetJob(0) == 11 then
  OnGameFlag(2127)
elseif GetJob(0) == 12 then
  OnGameFlag(2128)
elseif GetJob(0) == 13 then
  OnGameFlag(2129)
elseif GetJob(0) == 14 then
  OnGameFlag(2130)
end
do
  local local1 = {}
  local1.x, local1.y, local1.z = 0

  local function JumpUnit(unit, height) -- lines 1073-1095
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

  local function MoveCameraToUnit(unit, duration) -- lines 1099-1103
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  local function local4(arg5, arg6, arg7) -- lines 1107-1119
    local1.a, local1.b, local1.c = GetUnitPos(arg5)
    local1.aa, local1.bb, local1.cc = GetUnitPos(arg6)
    local1.a = (local1.a + local1.aa) / 2
    local1.b = (local1.b + local1.bb) / 2
    local1.c = (local1.c + local1.cc) / 2
    MoveCamera(arg7, local1.a, local1.b, local1.c - 0.15 + -0.25)
  end

  local function local5(arg8, arg9, arg10, arg11) -- lines 1123-1277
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
    local1.c = (local1.cz1 + local1.cz2) / 2
    MoveCamera(arg11, local1.a, local1.b, local1.c - 0.05 + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1279-1285
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  local1.camera = GetCameraDist()
  OnGameFlag(4000)
  ChangeCameraDist(125)
  LoadMesData("d0503.msg")
  OnGameFlag(4004)
  local1.HEROINE = LoadUnit(1, 19)
  local1.RUCIFY = LoadUnit(2, 1)
  local1.NPC = SearchUnitID(20, 8)
  local1.NPC2 = SearchUnitID(20, 42)
  UnloadUnit(local1.NPC2)
  SetUnitPos(0, 10.62, 0.0078, 0.74)
  SetUnitPos(local1.HEROINE, 0.37, 0.0078, 0.84)
  SetUnitPos(local1.RUCIFY, 10.37, 0.0078, 0.84)
  SetUnitPos(local1.NPC, 0, 0.0078, -0.8)
  SetUnitDir(0, 3)
  SetUnitDir(local1.HEROINE, 3)
  SetUnitDir(local1.NPC, 1)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  RegistTalkInfoL("店主", "Shop Owner　", "Shop Owner　", local1.NPC)
  CharCameraMode(local1.HEROINE)
  WaitTime(1)
  Fadein(true, false, 60)
  MoveUnit(local1.HEROINE, -0.4, 0, -0.6, true)
  WaitFade()
  WaitMoveUnit(local1.HEROINE)
  SetUnitPos(0, 0.72, 0.0078, 0.84)
  MoveUnit(0, -0.5, 0, -0.7, true)
  WaitTime(0.3)
  SetUnitPos(local1.RUCIFY, 0.62, 0.0078, 1.04)
  MoveUnit(local1.RUCIFY, -0.4, 0, -0.5, true)
  WaitMoveUnit(0)
  WaitMoveUnit(local1.RUCIFY)
  SetCameraToUnit(local1.HEROINE)
  WaitTime(0.5)
  MoveCameraToUnit(local1.NPC, 30)
  WaitMoveCamera()
  SetMes(0)
  WaitMoveCamera()
  WaitTime(1)
  SetUnitDir(local1.NPC, 0)
  WaitTime(1)
  StartAutoEmotion(local1.NPC, 5, 1)
  PlaySe(55)
  WaitTime(0.5)
  local5(0, local1.HEROINE, local1.RUCIFY, 30)
  WaitMoveCamera()
  StartAutoEmotion(0, 1, 1)
  StartAutoEmotion(local1.HEROINE, 1, 1)
  StartAutoEmotion(local1.RUCIFY, 1, 1)
  PlaySe(54)
  WaitTime(1)
  MoveCameraToUnit(local1.NPC, 50)
  MoveUnit(local1.HEROINE, -0.2, 0, -0.65, true)
  MoveUnit(0, -0.1, 0, -0.65, true)
  MoveUnit(local1.RUCIFY, -0.2, 0, -0.65, true)
  WaitMoveUnit(local1.HEROINE)
  SetUnitDir(local1.HEROINE, 2)
  WaitMoveCamera()
  WaitTime(0.5)
  local5(local1.NPC, local1.HEROINE, local1.RUCIFY, 30)
  WaitMoveCamera()
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  StartAutoEmotion(local1.RUCIFY, 0, 1, 96, true)
  WaitTime(0.3)
  SetUnitDir(0, 0)
  StartAutoEmotion(0, 5, 1)
  WaitTime(1)
  MoveCameraToUnit(local1.NPC, 30)
  WaitMoveCamera()
  SetMes(3)
  WaitTime(0.5)
  local5(local1.NPC, local1.HEROINE, 0, 30)
  WaitMoveCamera()
  SetUnitDir(0, 3)
  SetMes(4)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  SetUnitDir(0, 0)
  StartAutoEmotion(0, 0, 1, 96, true)
  WaitTime(0.3)
  StartAutoEmotion(local1.RUCIFY, 5, 1)
  WaitTime(1)
  MoveCameraToUnit(local1.NPC, 30)
  SetUnitDir(0, 3)
  WaitMoveCamera()
  SetMes(6)
  WaitTime(0.5)
  local5(local1.NPC, local1.HEROINE, 0, 30)
  WaitMoveCamera()
  SetMes(7)
  WaitTime(0.5)
  SetMes(8)
  WaitTime(0.5)
  SetUnitDir(0, 0)
  StartAutoEmotion(0, 5, 1)
  StartAutoEmotion(local1.RUCIFY, 5, 1)
  WaitTime(1.5)
  MoveCameraToUnit(local1.NPC, 30)
  SetUnitDir(0, 3)
  WaitMoveCamera()
  SetMes(9)
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  local5(local1.NPC, local1.HEROINE, 0, 30)
  WaitMoveCamera()
  SetMes(11)
  WaitTime(0.5)
  SetMes(12)
  WaitTime(0.5)
  SetMes(13)
  WaitTime(0.5)
  SetMes(14)
  WaitTime(0.5)
  SetMes(15)
  WaitTime(0.5)
  MoveCameraToUnit(local1.NPC, 30)
  WaitMoveCamera()
  SetMes(16)
  WaitTime(0.5)
  local5(local1.NPC, local1.HEROINE, 0, 30)
  WaitMoveCamera()
  StartAutoEmotion(0, 0, 1, 96, true)
  StartAutoEmotion(local1.RUCIFY, 0, 1)
  StartAutoEmotion(local1.HEROINE, 0, 1)
  WaitTime(1.3)
  MoveUnit(0, 0.4, 0, 0.5, true)
  MoveUnit(local1.RUCIFY, 0.3, 0, 0.5, true)
  StartEmotion(local1.HEROINE, 5)
  WaitTime(0.5)
  SetMes(17)
  EndEmotion(local1.HEROINE)
  WaitTime(0.5)
  local4(0, local1.RUCIFY, 30)
  SetUnitDir(0, 0)
  SetUnitDir(local1.RUCIFY, 2)
  WaitMoveCamera()
  StartAutoEmotion(0, 5, 1)
  StartAutoEmotion(local1.RUCIFY, 5, 1)
  WaitTime(1.3)
  SetMes(18)
  WaitTime(0.5)
  SetMes(19)
  WaitTime(0.5)
  MoveUnit(local1.HEROINE, 0.3, 0, 0.5, true)
  WaitMoveUnit(local1.HEROINE)
  SetMes(20)
  WaitTime(0.5)
  StartEmotion(0, 5)
  WaitTime(0.5)
  SetMes(21)
  EndEmotion(0)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  local1.eff = CreateEffect(local1.x - 0.07, local1.y + 0.25, local1.z + 0.1, 2, 236)
  PlaySe(115, 60)
  WaitTime(0.5)
  SetMes(22)
  WaitTime(0.5)
  StartAutoEmotion(0, 10, 1.5)
  StartAutoEmotion(local1.RUCIFY, 10, 1.5)
  WaitTime(2)
  SetMes(23)
  WaitTime(0.5)
  SetMes(24)
  WaitTime(0.5)
  SetMes(25)
  WaitTime(0.5)
  SetMes(26)
  WaitTime(0.5)
  StopBgm(120)
  StartEmotion(local1.HEROINE, 7)
  MoveUnit(local1.HEROINE, 0.1, 0, 0.1, true)
  WaitMoveUnit(local1.HEROINE)
  ShakeCamera(10, 0.1)
  SetMes(27)
  EndEmotion(local1.HEROINE)
  WaitTime(0.5)
  StartAutoEmotion(0, 19, 1)
  StartAutoEmotion(local1.RUCIFY, 19, 1)
  PlaySe(52)
  WaitTime(1.3)
  ShakeCamera(10, 0.1)
  SetMes(28)
  WaitTime(0.5)
  StartEmotion(0, 15)
  StartEmotion(local1.RUCIFY, 15)
  PlayBgm(15)
  MoveCameraToUnit(local1.NPC, 50)
  SetUnitDir(local1.NPC, 1)
  MoveUnit(local1.HEROINE, -0.4, 0, -0.6, true)
  MoveUnit(0, -0.4, 0, -0.5, true)
  MoveUnit(local1.RUCIFY, -0.3, 0, -0.5, true)
  WaitMoveUnit(0)
  WaitMoveUnit(local1.RUCIFY)
  WaitMoveUnit(local1.HEROINE)
  SetUnitDir(local1.HEROINE, 2)
  EndEmotion(0)
  EndEmotion(local1.RUCIFY)
  WaitTime(0.5)
  SetMes(29)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  local1.eff = CreateEffect(local1.x + 0.07, local1.y + 0.25, local1.z, 2, 236)
  PlaySe(115, 60)
  WaitTime(0.5)
  SetMes(30)
  WaitTime(0.5)
  local5(local1.NPC, local1.HEROINE, local1.RUCIFY, 30)
  StartAutoEmotion(local1.RUCIFY, 10, 1.5)
  WaitTime(1.8)
  WaitMoveCamera()
  SetMes(31)
  WaitTime(0.5)
  MoveCameraToUnit(local1.NPC, 30)
  WaitMoveCamera()
  SetMes(32)
  WaitTime(0.5)
  local5(local1.NPC, local1.HEROINE, local1.RUCIFY, 30)
  WaitMoveCamera()
  StartAutoEmotion(0, 10, 1.5)
  WaitTime(1)
  SetMes(33)
  WaitTime(0.5)
  SetUnitDir(local1.HEROINE, 1)
  StartAutoEmotion(local1.HEROINE, 10, 1.5)
  WaitTime(0.5)
  SetUnitDir(0, 0)
  WaitTime(0.5)
  StartAutoEmotion(local1.RUCIFY, 5, 1)
  StartAutoEmotion(0, 5, 1)
  WaitTime(1)
  SetUnitDir(local1.HEROINE, 2)
  SetUnitDir(0, 3)
  WaitTime(0.5)
  SetMes(34)
  WaitTime(0.5)
  SetMes(35)
  WaitTime(0.5)
  MoveCameraToUnit(local1.NPC, 30)
  WaitMoveCamera()
  local1.x, local1.y, local1.z = GetUnitPos(local1.NPC)
  local1.eff = CreateEffect(local1.x - 0.03, local1.y + 0.25, local1.z + 0.12, 2, 236)
  PlaySe(115, 60)
  WaitTime(0.5)
  SetMes(36)
  WaitTime(0.5)
  SetMes(37)
  WaitTime(0.5)
  SubItem(22, 5, 1)
  PlaySe(32)
  SetMes(59)
  WaitTime(0.5)
  AddMoney(4000)
  local5(local1.NPC, local1.HEROINE, 0, 30)
  WaitMoveCamera()
  SetMes(38)
  WaitTime(0.5)
  SetMes(39)
  WaitTime(0.5)
  StopBgm(60)
  Fadeout(true, false, 0, 60)
  WaitFade()
  ChangeMap(0, 6, 0)
  local1.HEROINE = LoadUnit(1, 19)
  local1.RUCIFY = LoadUnit(2, 1)
  WaitFrame(1)
  SetUnitPos(0, -7, 1.0078, 7)
  SetUnitPos(local1.HEROINE, -7.35, 1.0078, 7.12)
  SetUnitPos(local1.RUCIFY, -7.1, 1.0078, 7.55)
  EventCameraMode()
  SetCameraPos(-7.9, 1.0078, 6.1)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  Fadein(true, false, 60)
  MoveUnit(local1.HEROINE, -0.7, 0, -1, true)
  MoveUnit(0, -0.7, 0, -1, true)
  MoveUnit(local1.RUCIFY, -0.7, 0, -1, true)
  WaitFade()
  WaitMoveUnit(0)
  WaitMoveUnit(local1.RUCIFY)
  WaitMoveUnit(local1.HEROINE)
  local5(0, local1.HEROINE, local1.RUCIFY, 30)
  SetUnitDir(local1.RUCIFY, 3)
  SetUnitDir(local1.HEROINE, 1)
  SetUnitDir(0, 0)
  WaitMoveCamera()
  StartAutoEmotion(0, 10, 1.5)
  StartAutoEmotion(local1.RUCIFY, 10, 1.5)
  WaitTime(1.8)
  SetMes(40)
  WaitTime(0.5)
  SetMes(41)
  WaitTime(0.5)
  SetMes(42)
  WaitTime(0.5)
  StartEmotion(local1.HEROINE, 2)
  WaitTime(0.2)
  SetMes(43)
  EndEmotion(local1.HEROINE)
  WaitTime(0.5)
  SetMes(44)
  WaitTime(0.5)
  SetMes(45)
  MoveUnit(local1.HEROINE, -0.2, 0, -0.3, true)
  MoveUnit(0, -0.2, 0, -0.3, true)
  MoveUnit(local1.RUCIFY, -0.2, 0, -0.3, true)
  WaitMoveUnit(0)
  WaitMoveUnit(local1.RUCIFY)
  WaitMoveUnit(local1.HEROINE)
  local5(0, local1.HEROINE, local1.RUCIFY, 30)
  WaitMoveCamera()
  SetUnitDir(0, 0)
  StartEmotion(0, 1)
  PlaySe(54)
  WaitTime(0.5)
  SetMes(46)
  EndEmotion(0)
  WaitTime(0.5)
  SetUnitDir(local1.RUCIFY, 3)
  SetUnitDir(local1.HEROINE, 1)
  SetMes(47)
  WaitTime(0.5)
  StartEmotion(local1.HEROINE, 1)
  PlaySe(54)
  WaitTime(0.5)
  SetMes(48)
  EndEmotion(local1.HEROINE)
  WaitTime(0.5)
  SetMes(49)
  WaitTime(0.5)
  StartAutoEmotion(local1.HEROINE, 10, 1.5)
  WaitTime(1.8)
  SetMes(50)
  WaitTime(0.5)
  StartEmotion(0, 1)
  PlaySe(54)
  WaitTime(0.5)
  SetMes(51)
  EndEmotion(0)
  WaitTime(0.5)
  SetMes(52)
  WaitTime(0.5)
  StartEmotion(local1.HEROINE, 2)
  WaitTime(0.5)
  MoveUnit(local1.HEROINE, -1, 0, -1.4, true)
  StartAutoEmotion(0, 5, 1)
  PlaySe(52)
  SetUnitDir(0, 3)
  WaitTime(1.3)
  SetMes(53)
  WaitTime(0.5)
  StartAutoEmotion(0, 10, 1.5)
  StartAutoEmotion(local1.RUCIFY, 10, 1.5)
  WaitTime(1.8)
  SetMes(54)
  WaitTime(0.5)
  SetMes(55)
  WaitTime(0.5)
  EndEmotion(local1.HEROINE)
  MoveCameraToUnit(local1.HEROINE, 30)
  SetUnitDir(local1.HEROINE, 1)
  WaitMoveCamera()
  SetMes(56)
  WaitTime(0.5)
  local4(0, local1.RUCIFY, 30)
  WaitMoveCamera()
  SetMes(57)
  WaitTime(0.5)
  SetMes(58)
  WaitTime(0.5)
  StartEmotion(0, 15)
  StartEmotion(local1.RUCIFY, 15)
  MoveUnit(0, -2, 0, -2.6, true)
  MoveUnit(local1.RUCIFY, -2, 0, -2.6, true)
  WaitTime(1)
  StopBgm(60)
  EndEmotion(0)
  EndEmotion(local1.RUCIFY)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.HEROINE)
  UnloadUnit(local1.RUCIFY)
  AddGuildFame(100)
  UnloadMesData()
  SetGameProgress(506)
  SetMainQuestID(49)
  OffGameFlag(4004)
  OffGameFlag(4000)
  PartyIn(0, 0)
  CharCameraMode(0)
  ChangeCameraDist(local1.camera)
  ChangeMap(90, 0, 0)
end
