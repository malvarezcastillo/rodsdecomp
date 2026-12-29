Fadeout(true, true, 0, 60)
WaitFade()
OnGameFlag(4001)
OnGameFlag(4000)
do
  local local1 = {}

  local function MoveCameraToUnit(unit, duration) -- lines 1004-1006
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1008-1014
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.a = (local1.a + local1.aa) / 2
    local1.b = (local1.b + local1.bb) / 2
    local1.c = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  local function MoveCameraBetween3(unit1, unit2, unit3, duration) -- lines 1016-1093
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
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1095-1098
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  local function PlacePartyNearHero() -- lines 1101-1132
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

  HideParty(1, true)
  HideParty(2, true)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  WaitCameraDist()
  LoadMesData("d0458.msg")
  PartyIn(0, 0)
  EventCameraMode()
  local1.HEROINE = LoadUnit(1, 19)
  local1.LICIRU = LoadUnit(4, 18)
  local1.BOSS = LoadUnit(19, 72)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  PlayBgm(27)
  SetUnitDir(0, 3)
  SetUnitDir(local1.HEROINE, 3)
  SetUnitDir(local1.LICIRU, 3)
  SetUnitDir(local1.BOSS, 1)
  local1.x, local1.y, local1.z = 0.75, 0.0078, 4
  SetUnitPos(0, local1.x - 0.72, local1.y, local1.z - 0.72)
  SetUnitPos(local1.HEROINE, local1.x + 0.3, local1.y, local1.z - 0.2)
  SetUnitPos(local1.LICIRU, local1.x - 0.3, local1.y, local1.z + 0.3)
  SetUnitPos(local1.BOSS, local1.x - 0.52 - 0.6, local1.y, local1.z - 0.52 - 0.4)
  local1.x, local1.y, local1.z = GetUnitOffset(local1.BOSS)
  SetUnitOffset(local1.BOSS, local1.x, local1.y - 0.1, local1.z)
  local1.x, local1.y, local1.z = GetUnitPos(local1.BOSS)
  SetEventMoveSpeedRate(local1.BOSS, 0.6)
  MoveCameraToUnit(local1.BOSS, 1)
  WaitMoveCamera()
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  SetUnitMotion(local1.HEROINE, 2)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  SetUnitMotion(local1.LICIRU, 2)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  Fadein(true, false, 60)
  WaitFade()
  PlaySe(148)
  SetUnitMotion(local1.BOSS, 3)
  SetUnitFixMotionFlag(local1.BOSS, false)
  WaitTime(0.3)
  Fadeout(true, false, 1, 1)
  WaitFade()
  Fadein(true, false, 5)
  ShakeCamera(60, 0.6)
  PlaySe(131)
  local1.x, local1.y, local1.z = GetUnitPos(local1.BOSS)
  CreateEffect(local1.x + 0.4, local1.y, local1.z + 0.4, 2, 65, false, 1.5)
  StartAutoEmotion(0, 0, 0.7)
  WaitFade()
  Fadeout(true, false, 1, 1)
  WaitFade()
  Fadein(true, false, 5)
  MoveCamera(15, 1, 0, 1, true)
  SetUnitMotion(0, 7)
  SetUnitFixMotionFlag(0, false)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  local1.cnt = 30
  while local1.cnt > 0 do
    local1.x = local1.x + 0.02
    local1.z = local1.z + 0.02
    SetUnitPos(0, local1.x, local1.y, local1.z)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  StopSe(-1, 60)
  SetUnitDir(local1.HEROINE, 0)
  SetUnitDir(local1.LICIRU, 2)
  local1.cnt = 40
  while local1.cnt > 0 do
    local1.x = local1.x + 0.002
    local1.z = local1.z + 0.002
    SetUnitPos(0, local1.x, local1.y, local1.z)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  SetMes(0)
  WaitTime(0.5)
  MoveCameraToUnit(local1.HEROINE, 7)
  WaitMoveCamera()
  WaitTime(0.1)
  SetMes(1)
  WaitTime(0.5)
  MoveCameraToUnit(0, 7)
  WaitMoveCamera()
  WaitTime(0.1)
  SetMes(2)
  WaitTime(0.5)
  SetUnitDir(local1.HEROINE, 3)
  SetUnitDir(local1.LICIRU, 3)
  MoveCameraToUnit(local1.LICIRU, 7)
  WaitMoveCamera()
  WaitTime(0.1)
  SetMes(3)
  WaitTime(0.5)
  Fadeout(true, false, 0, 10)
  WaitFade()
  ChangeCameraDist(130, 60)
  local1.x, local1.y, local1.z = GetUnitPos(local1.BOSS)
  SetCameraPos(local1.x, local1.y, local1.z + -0.25 + 0.3)
  MoveCameraToUnit(local1.BOSS, 120)
  Fadein(true, false, 10)
  WaitFade()
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  WaitMoveCamera()
  CharCameraMode(local1.BOSS)
  WaitTime(0.3)
  MoveUnit(local1.BOSS, 0.11, 0, 0.11, true)
  WaitMoveUnit(local1.BOSS)
  local1.x, local1.y, local1.z = GetCameraPos()
  PlaySe(183)
  ShakeCamera(10, 0.5)
  WaitTime(0.5)
  WaitTime(0.3)
  MoveUnit(local1.BOSS, 0.11, 0, 0.11, true)
  WaitMoveUnit(local1.BOSS)
  local1.x, local1.y, local1.z = GetCameraPos()
  PlaySe(183)
  ShakeCamera(10, 0.5)
  WaitTime(0.5)
  WaitTime(0.3)
  MoveUnit(local1.BOSS, 0.11, 0, 0.11, true)
  WaitMoveUnit(local1.BOSS)
  local1.x, local1.y, local1.z = GetCameraPos()
  PlaySe(183)
  ShakeCamera(10, 0.5)
  WaitTime(0.5)
  WaitTime(0.3)
  MoveUnit(local1.BOSS, 0.11, 0, 0.11, true)
  WaitMoveUnit(local1.BOSS)
  local1.x, local1.y, local1.z = GetCameraPos()
  PlaySe(183)
  ShakeCamera(10, 0.5)
  SetCameraToUnit(local1.BOSS)
  WaitTime(0.5)
  MoveCameraToUnit(0, 10)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(7)
  WaitTime(0.5)
  MoveCamera(120, -0.3, 0, -0.3, true)
  MoveUnit(local1.HEROINE, -0.3, 0, -0.3, true)
  MoveUnit(local1.LICIRU, -0.3, 0, -0.1, true)
  WaitMoveUnit(local1.HEROINE)
  WaitTime(0.1)
  MoveCamera(0, 0, 0, 0, true)
  Fadeout(true, false, 1, 1)
  WaitFade()
  SetUnitAlpha(0, 0, 0.016666666666666666)
  SetUnitAlpha(local1.BOSS, 0, 0.016666666666666666)
  ChangeCameraDist(100, 1)
  local1.x, local1.y, local1.z = GetUnitPos(local1.HEROINE)
  PlaySe(139)
  local1.eff1 = CreateEffect(local1.x, local1.y, local1.z, 2, 24)
  local1.eff2 = CreateEffect(local1.x, local1.y + 0.2, local1.z + 0.4, 2, 97, false, 4)
  local1.eff3 = CreateEffect(local1.x + 0.8, local1.y + 0.2, local1.z + 0.4, 2, 97, false, 4)
  local1.eff4 = CreateEffect(local1.x - 0.8, local1.y + 0.2, local1.z + 0.4, 2, 97, false, 4)
  SetCameraPos(local1.x, local1.y, local1.z + -0.25 + 0.2)
  MoveCameraToUnit(local1.HEROINE, 60)
  SetUnitMotion(local1.HEROINE, 6)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  Fadein(true, false, 40)
  WaitTime(1)
  Fadeout(true, false, 1, 1)
  WaitFade()
  DeleteEffect(local1.eff1)
  DeleteEffect(local1.eff2)
  DeleteEffect(local1.eff3)
  DeleteEffect(local1.eff4)
  local1.x, local1.y, local1.z = GetUnitPos(local1.LICIRU)
  PlaySe(139)
  local1.eff1 = CreateEffect(local1.x, local1.y, local1.z, 2, 24)
  local1.eff2 = CreateEffect(local1.x, local1.y + 0.2, local1.z + 0.6, 2, 97, false, 4)
  local1.eff3 = CreateEffect(local1.x + 0.8, local1.y + 0.2, local1.z + 0.4, 2, 97, false, 4)
  local1.eff4 = CreateEffect(local1.x - 0.8, local1.y + 0.2, local1.z + 0.4, 2, 97, false, 4)
  SetCameraPos(local1.x, local1.y, local1.z + -0.25 - 0.2)
  MoveCameraToUnit(local1.LICIRU, 60)
  SetUnitMotion(local1.LICIRU, 6)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  Fadein(true, false, 40)
  WaitTime(1)
  Fadeout(true, false, 1, 1)
  WaitFade()
  SetUnitMotion(local1.HEROINE, 2)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  SetUnitMotion(local1.LICIRU, 2)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  SetUnitAlpha(local1.BOSS, 1, 0.016666666666666666)
  DeleteEffect(local1.eff1)
  DeleteEffect(local1.eff2)
  DeleteEffect(local1.eff3)
  DeleteEffect(local1.eff4)
  ChangeCameraDist(130, 100)
  local1.x, local1.y, local1.z = GetUnitPos(local1.BOSS)
  SetCameraPos(local1.x, local1.y, local1.z + -0.25)
  Fadein(true, false, 10)
  WaitFade()
  PlaySe(409)
  CreateEffect(local1.x - 0.2, local1.y, local1.z - 0.1, 2, 172)
  WaitTime(0.2)
  CreateEffect(local1.x + 0.2, local1.y, local1.z - 0.2, 2, 172)
  PlaySe(131, 64)
  ShakeCamera(10, 0.5)
  local1.eff1 = CreateEffect(local1.x - 0.2, local1.y, local1.z + 0, 2, 2)
  WaitTime(0.1)
  PlaySe(131)
  ShakeCamera(10, 0.5)
  local1.eff2 = CreateEffect(local1.x - 0.1, local1.y, local1.z + 0.2, 2, 2)
  WaitTime(0.1)
  PlaySe(131)
  ShakeCamera(10, 0.5)
  local1.eff3 = CreateEffect(local1.x + 0.1, local1.y, local1.z + 0.2, 2, 2)
  CreateEffect(local1.x - 0.2, local1.y, local1.z - 0.1, 2, 171)
  WaitTime(0.2)
  CreateEffect(local1.x + 0.2, local1.y, local1.z - 0.2, 2, 171)
  PlaySe(131)
  ShakeCamera(10, 0.5)
  SetUnitMotion(local1.BOSS, 7)
  WaitTime(0.5)
  WaitTime(0.5)
  Fadeout(true, false, 1, 1)
  WaitFade()
  ChangeCameraDist(130, 1)
  SetUnitAlpha(0, 1, 0.016666666666666666)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  SetCameraPos(local1.x, local1.y, local1.z + -0.25)
  Fadein(true, false, 10)
  WaitFade()
  SetMes(8)
  WaitTime(0.5)
  DeleteEffect(local1.eff1)
  DeleteEffect(local1.eff2)
  DeleteEffect(local1.eff3)
  SetUnitFixMotionFlag(local1.BOSS, false)
  SetMesAsync(9)
  PlaySe(154)
  Fadeout(true, false, 1, 1)
  WaitFade()
  ChangeCameraDist(100, 1)
  Fadein(true, false, 5)
  WaitFade()
  Fadeout(true, false, 1, 1)
  WaitFade()
  Fadein(true, false, 5)
  WaitFade()
  Fadeout(true, false, 1, 1)
  WaitFade()
  Fadein(true, false, 5)
  WaitFade()
  WaitMes()
  WaitTime(0.5)
  PlaySe(394)
  Fadeout(true, false, 1, 30)
  MoveCameraToUnit(local1.BOSS, 20)
  SetUnitMotion(0, 3)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  local1.cnt = 15
  while local1.cnt > 0 do
    local1.x = local1.x - 0.02
    local1.z = local1.z - 0.017
    SetUnitPos(0, local1.x, local1.y, local1.z)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  WaitUnitMotion(0)
  SetUnitFixMotionFlag(0, false)
  WaitFade()
  PlaySe(112)
  WaitTime(0.5)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  CreateEffect(local1.x - 0.2, local1.y, local1.z - 0.2, 2, 6, false, 2)
  Fadein(true, false, 150)
  ChangeCameraDist(130, 150)
  SetUnitMotion(local1.BOSS, 7)
  WaitFade()
  WaitTime(0.5)
  WaitTime(0.5)
  SetUnitFixMotionFlag(local1.BOSS, false)
  SetUnitMotion(local1.BOSS, 8)
  SetUnitFixMotionFlag(local1.BOSS, false)
  WaitTime(0.4)
  PlaySe(80)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  StopBgm(120)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  SetUnitMotion(0, 1)
  SetUnitFixMotionFlag(0, false)
  SetUnitMotion(local1.HEROINE, 1)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  SetUnitMotion(local1.LICIRU, 1)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  MoveCameraToUnit(0, 60)
  WaitMoveCamera()
  WaitTime(0.5)
  WaitTime(0.5)
  PlayBgm(3)
  MoveUnit(local1.HEROINE, local1.x + 0.15, local1.y, local1.z - 0.15)
  MoveUnit(local1.LICIRU, local1.x - 0.15, local1.y, local1.z + 0.15)
  Fadeout(true, false, 1, 1)
  WaitFade()
  Fadein(true, false, 20)
  StartEmotion(local1.HEROINE, 22)
  StartEmotion(local1.LICIRU, 22)
  SetMes(11)
  WaitTime(0.5)
  SetMes(12)
  WaitTime(0.5)
  StartEmotion(0, 22)
  WaitTime(0.5)
  SetMes(13)
  WaitTime(0.5)
  WaitTime(0.5)
  EndEmotion(0)
  EndEmotion(local1.HEROINE)
  EndEmotion(local1.LICIRU)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.BOSS)
  MoveCamera(60, local1.x + 0.15 + 0.1, local1.y, local1.z + -0.25 + 0.1)
  WaitMoveCamera()
  WaitTime(0.5)
  SetUnitAlpha(local1.BOSS, 0, 1)
  WaitTime(1)
  WaitTime(0.5)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.BOSS)
  local1.eff = CreateEffect(local1.x, local1.y + 0.05, local1.z - 0.15, 2, 235)
  PlaySe(62)
  UnloadUnit(local1.BOSS)
  WaitTime(0.5)
  WaitTime(0.5)
  StartEmotion(0, 0, 96, true)
  WaitTime(1)
  EndEmotion(0)
  WaitTime(0.5)
  MoveCamera(60, local1.x + 0.15, local1.y, local1.z + -0.25)
  MoveUnit(0, local1.x + 0.15, local1.y, local1.z + 0.15 - 0.2)
  WaitMoveUnit(0)
  SetUnitDir(local1.HEROINE, 3)
  SetUnitDir(local1.LICIRU, 3)
  WaitTime(0.5)
  WaitTime(0.5)
  SetUnitDir(0, 0)
  WaitTime(0.5)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  CreateEffect(local1.x - 0.07, local1.y + 0.25, local1.z + 0.1, 2, 236)
  PlaySe(115, 60)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(14)
  WaitTime(0.5)
  WaitTime(0.5)
  PlaySe(4, 127)
  SetMes(15)
  WaitTime(0.5)
  WaitTime(0.5)
  MoveCamera(10, 0.2, 0, 0.05, true)
  WaitMoveCamera()
  WaitTime(0.2)
  SetEventMoveSpeedRate(local1.HEROINE, 0.6)
  MoveUnit(local1.HEROINE, -0.15, 0, -0.01, true)
  StartEmotion(local1.HEROINE, 22)
  SetMes(17)
  WaitTime(0.5)
  SetUnitDir(0, 1)
  StartEmotion(0, 2, 96, true)
  SetMes(18)
  WaitTime(0.5)
  EndEmotion(local1.HEROINE)
  MoveCameraBetween(local1.LICIRU, 0, 10)
  WaitMoveCamera()
  WaitTime(0.2)
  EndEmotion(0)
  StartEmotion(local1.LICIRU, 17)
  SetMes(19)
  WaitTime(0.5)
  EndEmotion(local1.LICIRU)
  StartEmotion(0, 5)
  PlaySe(55)
  WaitTime(0.5)
  SetMes(20)
  WaitTime(0.5)
  StartEmotion(local1.LICIRU, 22)
  SetMes(21)
  WaitTime(0.5)
  EndEmotion(0)
  EndEmotion(local1.LICIRU)
  WaitTime(0.5)
  WaitTime(0.5)
  MoveCameraToUnit(0, 45)
  WaitMoveCamera()
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(22)
  WaitTime(0.5)
  SetMes(23)
  WaitTime(0.5)
  SetMes(24)
  WaitTime(0.5)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  local1.x, local1.y, local1.z = local1.x - 0.2, local1.y, local1.z + 2
  MoveCamera(160, local1.x - 0.05, local1.y, local1.z + -0.25 + 0.3)
  WaitTime(0.5)
  SetEventMoveSpeedRate(0, 0.7)
  SetEventMoveSpeedRate(local1.HEROINE, 0.6)
  SetEventMoveSpeedRate(local1.LICIRU, 0.6)
  MoveUnit(0, local1.x, local1.y, local1.z)
  WaitTime(1)
  MoveUnit(local1.HEROINE, local1.x + 0.3, local1.y, local1.z - 0.5)
  MoveUnit(local1.LICIRU, local1.x + 0.1, local1.y, local1.z - 0.7)
  WaitMoveCamera()
  WaitTime(0.5)
  CreateEffect(local1.x - 0.05 - 0.05, local1.y + 0.05, local1.z + 0.3 + 0.2, 2, 235)
  PlaySe(62)
  WaitMoveUnit(0)
  WaitTime(0.5)
  StartEmotion(0, 0, 96, true)
  WaitTime(1)
  EndEmotion(0)
  WaitTime(0.5)
  MoveUnit(0, local1.x - 0.05, local1.y, local1.z + 0.3)
  WaitMoveUnit(0)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(25)
  WaitTime(0.5)
  PlaySe(552)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(26)
  WaitTime(0.5)
  WaitTime(0.5)
  StopBgm(120)
  StartEmotion(0, 10)
  WaitTime(1.5)
  EndEmotion(0)
  WaitTime(0.5)
  WaitTime(0.5)
  StartEmotion(0, 0, 96, true)
  WaitTime(1)
  EndEmotion(0)
  WaitTime(0.5)
  SetMes(27)
  WaitTime(0.5)
  MoveCamera(20, 0.1, 0, -0.15, true)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  MoveUnit(local1.HEROINE, local1.x + 0.3, local1.y, local1.z - 0.2)
  MoveUnit(local1.LICIRU, local1.x + 0.1, local1.y, local1.z - 0.35)
  StartEmotion(local1.LICIRU, 1)
  SetMes(28)
  WaitTime(0.5)
  EndEmotion(local1.LICIRU)
  SetUnitDir(0, 2)
  WaitTime(0.5)
  SetMes(29)
  WaitTime(0.5)
  PlaySe(552)
  WaitTime(0.5)
  WaitTime(0.5)
  SetUnitDir(local1.LICIRU, 1)
  WaitTime(0.5)
  SetUnitDir(local1.HEROINE, 3)
  WaitTime(0.5)
  SetMes(30)
  WaitTime(0.5)
  SetMes(31)
  WaitTime(0.5)
  MoveCameraBetween(local1.HEROINE, local1.LICIRU, 45)
  WaitMoveCamera()
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(32)
  WaitTime(0.5)
  WaitTime(0.5)
  Fadeout(true, false, 1, 1)
  WaitFade()
  Fadein(true, false, 5)
  StartEmotion(local1.LICIRU, 0, 96, true)
  StartEmotion(local1.HEROINE, 0)
  SetMes(33)
  WaitTime(0.5)
  EndEmotion(local1.HEROINE)
  EndEmotion(local1.LICIRU)
  MoveCameraToUnit(0, 45)
  WaitMoveCamera()
  WaitTime(0.5)
  WaitTime(0.5)
  PlayBgm(16)
  SetMes(34)
  WaitTime(0.5)
  MoveCameraBetween3(0, local1.HEROINE, local1.LICIRU, 15)
  WaitMoveCamera()
  StartEmotion(local1.LICIRU, 15)
  WaitTime(0.5)
  SetUnitDir(local1.LICIRU, 0)
  WaitTime(0.3)
  SetUnitDir(local1.LICIRU, 1)
  WaitTime(0.3)
  SetUnitDir(local1.LICIRU, 0)
  WaitTime(0.5)
  SetMes(35)
  WaitTime(0.5)
  EndEmotion(local1.LICIRU)
  SetUnitDir(local1.HEROINE, 0)
  StartEmotion(0, 10)
  WaitTime(1.5)
  EndEmotion(0)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(36)
  WaitTime(0.5)
  SetMes(37)
  WaitTime(0.5)
  PlaySe(4, 127)
  SetMes(38)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  StopBgm(120)
  WaitFrame(120)
  WaitFade()
  SetGameProgress(418)
  UnloadMesData()
  ClearTalkInfo()
  SetMainQuestID(29)
  UnloadUnit(local1.HEROINE)
  UnloadUnit(local1.LICIRU)
  HideParty(1, false)
  HideParty(2, false)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  PartyIn(0, 0)
  CharCameraMode(0)
  AddItem(22, 4, 1)
  AddItem(22, 3, 1)
  SetUnitPos(0, 0, 0.0078, 4.68)
  PlacePartyNearHero()
  OffGameFlag(4004)
  OffGameFlag(4001)
  OffGameFlag(4000)
  OffGameFlag(4006)
  OffGameFlag(4007)
  PlayBgm(4)
  SetFieldBgmNo(4)
  Fadein(true, true, 60)
  WaitFade()
end
