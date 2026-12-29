Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}

  local function PlacePartyNearHero() -- lines 1003-1059
    Pass()
    local1.PT1 = GetChrType(1)
    local1.PT2 = GetChrType(2)
    local1.x, local1.y, local1.z = GetUnitPos(0)
    local1.dir = GetUnitDir(0)
    if local1.dir == 6 then
      local1.dir = 1
    elseif local1.dir == 4 then
      local1.dir = 2
    elseif local1.dir == 7 then
      local1.dir = 0
    elseif local1.dir == 5 then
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

  LoadMesData("s0045g.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1075-1089
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local1.RUCIFY = LoadUnit(2, 1)
  SetUnitPos(0, -8.7175, 0.0078, 9.4661)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  x, y, z = GetUnitPos(0)
  SetUnitPos(local1.RUCIFY, x - 0.5, y, z - 0.2)
  SetUnitDir(0, 3)
  SetUnitDir(local1.RUCIFY, 1)
  OnGameFlag(4001)
  OnGameFlag(4000)
  local1.WAIT_TENGO = 0.4
  local1.WAIT_LONG = 1.5
  local1.WAIT_NORMAL = 1
  local1.WAIT_SHORT = 0.7
  local1.DEMOCAMERA_Z = 0.3
  local1.FLAME_CAMERA_TOPFAST = 20
  local1.FLAME_CAMERA_FAST = 30
  local1.FLAME_CAMERA_NORMAL = 45
  local1.FLAME_CAMERA_LATE = 60
  local1.EMOON_NORMAL = 96
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  EventCameraMode()
  x, y, z = GetMidpoint(0, local1.RUCIFY)
  SetCameraPos(x, y, z - local1.DEMOCAMERA_Z)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  SetMes(2)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  WaitTime(local1.WAIT_TENGO)
  x, y, z = GetUnitPos(local1.RUCIFY)
  MoveUnit(local1.RUCIFY, x + 0.05, y, z - 0.2)
  WaitMoveUnit(local1.RUCIFY)
  WaitTime(local1.WAIT_TENGO)
  StartEmotion(local1.RUCIFY, 0, local1.EMOON_NORMAL)
  PlaySe(41)
  WaitTime(local1.WAIT_SHORT)
  EndEmotion(local1.RUCIFY)
  WaitTime(local1.WAIT_TENGO)
  SetUnitDir(local1.RUCIFY, 1)
  WaitTime(local1.WAIT_TENGO)
  SetMes(4)
  WaitTime(0.5)
  WaitTime(local1.WAIT_TENGO)
  StartEmotion(0, 5, local1.EMOON_NORMAL)
  PlaySe(55)
  WaitTime(local1.WAIT_NORMAL)
  EndEmotion(0)
  WaitTime(local1.WAIT_TENGO)
  SetMes(5)
  WaitTime(0.5)
  WaitTime(local1.WAIT_TENGO)
  StartEmotion(local1.RUCIFY, 36, local1.EMOON_NORMAL)
  PlaySe(55)
  WaitTime(local1.WAIT_NORMAL)
  EndEmotion(local1.RUCIFY)
  WaitTime(local1.WAIT_TENGO)
  SetMes(6)
  WaitTime(0.5)
  WaitTime(local1.WAIT_TENGO)
  StartEmotion(0, 10, local1.EMOON_NORMAL)
  WaitTime(local1.WAIT_NORMAL)
  EndEmotion(0)
  WaitTime(local1.WAIT_TENGO)
  SetMes(7)
  WaitTime(0.5)
  WaitTime(local1.WAIT_TENGO)
  x, y, z = GetUnitPos(local1.RUCIFY)
  MoveCamera(local1.FLAME_CAMERA_NORMAL, x, y, z - local1.DEMOCAMERA_Z)
  WaitMoveCamera()
  WaitTime(local1.WAIT_TENGO)
  SetMes(8)
  WaitTime(0.5)
  SetMes(9)
  WaitTime(0.5)
  WaitTime(local1.WAIT_TENGO)
  StartEmotion(local1.RUCIFY, 1, local1.EMOON_NORMAL)
  PlaySe(54)
  WaitTime(local1.WAIT_NORMAL)
  EndEmotion(local1.RUCIFY)
  WaitTime(local1.WAIT_TENGO)
  SetMes(10)
  WaitTime(0.5)
  WaitTime(local1.WAIT_TENGO)
  StartEmotion(0, 10, local1.EMOON_NORMAL)
  WaitTime(local1.WAIT_NORMAL)
  EndEmotion(0)
  WaitTime(local1.WAIT_TENGO)
  SetMes(11)
  WaitTime(0.5)
  SetMes(12)
  WaitTime(0.5)
  SetMes(13)
  WaitTime(0.5)
  ClearTalkInfo()
  Fadeout(true, false, 1, 30)
  WaitFade()
  UnloadUnit(local1.RUCIFY)
  Set2DEffect(true, 0)
  ChangeMap(63, 0, 0)
  DispExtraCharacter(false)
  local1.FRIEND = LoadUnit(20, 41)
  local1.KID = LoadUnit(20, 77)
  SetUnitPos(local1.FRIEND, 0.2125, -4.9922, -0.20229999999999998)
  SetUnitDir(local1.FRIEND, 1)
  SetUnitPos(local1.KID, -0.05, 0.0078, 0.30000000000000004)
  SetUnitDir(local1.KID, 0)
  EventCameraMode()
  x, y, z = GetUnitPos(local1.KID)
  SetCameraPos(x, y, z + -0.25)
  Fadein(true, false, 30)
  WaitFade()
  local1.X, local1.Y, local1.Z = GetUnitPos(local1.KID)
  local1.BURU_N = 0
  while 2 > local1.BURU_N do
    local1.cnt = 0
    while 5 > local1.cnt do
      local1.X = local1.X - 0.001
      SetUnitPos(local1.KID, local1.X, local1.Y, local1.Z)
      WaitTime(0.005)
      local1.cnt = local1.cnt + 1
    end
    WaitTime(0.02)
    local1.cnt = 0
    while 5 > local1.cnt do
      local1.X = local1.X + 0.001
      SetUnitPos(local1.KID, local1.X, local1.Y, local1.Z)
      WaitTime(0.005)
      local1.cnt = local1.cnt + 1
      DPRINT("right_count", local1.cnt)
    end
    WaitTime(0.02)
    local1.cnt = 0
    while 3 > local1.cnt do
      local1.X = local1.X - 0.001
      SetUnitPos(local1.KID, local1.X, local1.Y, local1.Z)
      WaitTime(0.003)
      local1.cnt = local1.cnt + 1
      DPRINT("left_count", local1.cnt)
    end
    WaitTime(0.02)
    local1.cnt = 0
    while 3 > local1.cnt do
      local1.X = local1.X + 0.001
      SetUnitPos(local1.KID, local1.X, local1.Y, local1.Z)
      WaitTime(0.003)
      local1.cnt = local1.cnt + 1
    end
    WaitTime(0.02)
    local1.BURU_N = local1.BURU_N + 1
  end
  SetMes(14)
  WaitTime(0.5)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.KID)
  WaitTime(local1.WAIT_TENGO)
  StartEmotion(local1.KID, 10, local1.EMOON_NORMAL)
  WaitTime(local1.WAIT_NORMAL)
  EndEmotion(local1.KID)
  WaitTime(local1.WAIT_TENGO)
  SetMes(15)
  WaitTime(0.5)
  SetMes(22)
  WaitTime(0.5)
  SetMes(22)
  WaitTime(0.5)
  SetMes(16)
  WaitTime(0.5)
  WaitTime(local1.WAIT_TENGO)
  SetUnitDir(local1.KID, 1)
  WaitTime(local1.WAIT_TENGO)
  SetUnitDir(local1.KID, 0)
  WaitTime(local1.WAIT_TENGO)
  SetUnitDir(local1.KID, 1)
  WaitTime(local1.WAIT_TENGO)
  SetMes(17)
  WaitTime(0.5)
  WaitTime(local1.WAIT_TENGO)
  StartEmotion(local1.KID, 10, local1.EMOON_NORMAL)
  WaitTime(local1.WAIT_LONG)
  EndEmotion(local1.KID)
  WaitTime(local1.WAIT_TENGO)
  SetMes(18)
  WaitTime(0.5)
  WaitTime(local1.WAIT_TENGO)
  SetUnitDir(local1.KID, 1)
  WaitTime(local1.WAIT_TENGO)
  SetUnitDir(local1.KID, 0)
  WaitTime(local1.WAIT_TENGO)
  SetUnitDir(local1.KID, 1)
  WaitTime(local1.WAIT_TENGO)
  StartEmotion(local1.KID, 1, local1.EMOON_NORMAL)
  WaitTime(local1.WAIT_LONG)
  EndEmotion(local1.KID)
  WaitTime(local1.WAIT_TENGO)
  SetMes(19)
  WaitTime(0.5)
  local1.PHANTOM = LoadUnit(19, 21)
  x, y, z = GetUnitPos(local1.KID)
  SetUnitPos(local1.PHANTOM, x + 0.25, y, z - 0.35)
  RegistTalkInfoL("お化け ", "Ghost　", "Ghost　", local1.PHANTOM, 80)
  SetMes(20)
  WaitTime(0.5)
  WaitTime(local1.WAIT_TENGO)
  SetUnitDir(local1.KID, 2)
  WaitTime(local1.WAIT_TENGO)
  SetMes(21)
  WaitTime(0.5)
  WaitTime(local1.WAIT_TENGO)
  StartEmotion(local1.KID, 10, local1.EMOON_NORMAL)
  WaitTime(local1.WAIT_LONG)
  EndEmotion(local1.KID)
  WaitTime(local1.WAIT_TENGO)
  SetMes(22)
  WaitTime(0.5)
  WaitTime(local1.WAIT_TENGO)
  SetMes(23)
  WaitTime(0.5)
  Fadeout(true, false, 1, 30)
  WaitFade()
  ClearTalkInfo()
  UnloadUnit(local1.FRIEND)
  UnloadUnit(local1.KID)
  UnloadUnit(local1.PHANTOM)
  Set2DEffect(false)
  DispExtraCharacter(true)
  ChangeMap(25, 6, 0)
  local1.RUCIFY = LoadUnit(2, 1)
  SetUnitPos(0, -8.7175, 0.0078, 9.4661)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  x, y, z = GetUnitPos(0)
  SetUnitPos(local1.RUCIFY, x - 0.5, y, z)
  SetUnitDir(0, 0)
  SetUnitDir(local1.RUCIFY, 1)
  ChangeCameraDist(130)
  EventCameraMode()
  x, y, z = GetMidpoint(0, local1.RUCIFY)
  SetCameraPos(x, y, z - 0.2)
  WaitTime(0.5)
  Fadein(true, false, 30)
  WaitFade()
  x, y, z = GetUnitPos(0)
  MoveCamera(local1.FLAME_CAMERA_NORMAL, x, y, z - local1.DEMOCAMERA_Z)
  WaitMoveCamera()
  WaitTime(local1.WAIT_TENGO)
  StartEmotion(0, 10, local1.EMOON_NORMAL)
  WaitTime(local1.WAIT_NORMAL)
  EndEmotion(0)
  WaitTime(local1.WAIT_TENGO)
  SetMes(25)
  WaitTime(0.5)
  WaitTime(local1.WAIT_TENGO)
  x, y, z = GetMidpoint(local1.RUCIFY, 0)
  MoveCamera(local1.FLAME_CAMERA_FAST, x, y, z - local1.DEMOCAMERA_Z)
  WaitMoveCamera()
  StartEmotion(local1.RUCIFY, 0, local1.EMOON_NORMAL)
  PlaySe(41)
  WaitTime(local1.WAIT_SHORT)
  EndEmotion(local1.RUCIFY)
  WaitTime(local1.WAIT_TENGO)
  SetMes(26)
  WaitTime(0.5)
  SetMes(27)
  WaitTime(0.5)
  WaitTime(local1.WAIT_TENGO)
  StartEmotion(local1.RUCIFY, 5, local1.EMOON_NORMAL)
  PlaySe(55)
  WaitTime(local1.WAIT_NORMAL)
  EndEmotion(local1.RUCIFY)
  WaitTime(local1.WAIT_TENGO)
  SetMes(28)
  WaitTime(0.5)
  WaitTime(local1.WAIT_TENGO)
  x, y, z = GetUnitPos(0)
  MoveCamera(local1.FLAME_CAMERA_NORMAL, x, y, z - local1.DEMOCAMERA_Z)
  WaitMoveCamera()
  WaitTime(local1.WAIT_TENGO)
  SetMes(29)
  WaitTime(0.5)
  WaitTime(local1.WAIT_TENGO)
  StartEmotion(local1.RUCIFY, 5, local1.EMOON_NORMAL)
  PlaySe(55)
  WaitTime(local1.WAIT_NORMAL)
  EndEmotion(local1.RUCIFY)
  WaitTime(local1.WAIT_TENGO)
  SetMes(30)
  WaitTime(0.5)
  WaitTime(local1.WAIT_TENGO)
  StartEmotion(0, 10, local1.EMOON_NORMAL)
  WaitTime(local1.WAIT_NORMAL)
  EndEmotion(0)
  WaitTime(local1.WAIT_TENGO)
  SetMes(31)
  WaitTime(0.5)
  SetMes(32)
  WaitTime(0.5)
  WaitTime(local1.WAIT_TENGO)
  x, y, z = GetMidpoint(local1.RUCIFY, 0)
  MoveCamera(local1.FLAME_CAMERA_LATE, x, y, z - local1.DEMOCAMERA_Z)
  WaitMoveCamera()
  WaitTime(local1.WAIT_TENGO)
  SetMes(33)
  WaitTime(0.5)
  SetMes(34)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  OnGameFlag(848)
  UnloadUnit(local1.RUCIFY)
  OffGameFlag(4001)
  OffGameFlag(4000)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  HideParty(1, false)
  HideParty(2, false)
  PlacePartyNearHero()
  UnloadMesData()
  Fadein(true, true, 60)
  WaitFade()
end
