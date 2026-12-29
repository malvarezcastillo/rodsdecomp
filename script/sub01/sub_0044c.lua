Fadeout(true, true, 0, 60)
WaitTime(0.5)
DeleteAllEnemy()
WaitFade()
do
  local local1 = {}

  local function PlacePartyNearHero() -- lines 1007-1063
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

  local local3, local4, local5
  StopBgm(120)
  WaitFrame(60)
  LoadMesData("s0044c.msg")
  HideParty(1, true)
  HideParty(2, true)

  local function GetMidpoint(unit1, unit2) -- lines 1087-1101
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function PushBackUnit(unit, stepX, stepZ) -- lines 1105-1143
    local1.BACK_X = stepX
    local1.BACK_Z = stepZ
    local1.UNIT = unit
    local1.COUNT = 0
    local1.ax, local1.ay, local1.az = GetUnitPos(local1.UNIT)
    local1.cnt = 10
    while local1.cnt > 0 do
      local1.ax = local1.ax + local1.BACK_X
      local1.az = local1.az + local1.BACK_Z
      SetUnitPos(local1.UNIT, local1.ax, local1.ay, local1.az)
      WaitFrame(1)
      local1.cnt = local1.cnt - 1
    end
  end

  local1.LICIRU = LoadUnit(4, 1)
  local1.HEROINE = LoadUnit(1, 66)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  SetUnitPos(0, 15.25, 0.0078, 14.1472)
  local3, local4, local5 = GetUnitPos(0)
  SetUnitPos(local1.HEROINE, local3 + 0.25, local4, local5 + 0.25)
  SetUnitPos(local1.LICIRU, local3 - 0.2, local4, local5 - 0.15)
  SetUnitMotion(local1.LICIRU, 8)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  SetUnitDir(0, 3)
  SetUnitDir(local1.HEROINE, 3)
  SetUnitDir(local1.LICIRU, 1)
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
  local1.EMOON_NIGHTINFO = local1.EMOON_NORMAL
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  EventCameraMode()
  local3, local4, local5 = GetMidpoint(0, local1.LICIRU)
  SetCameraPos(local3, local4, local5 + -0.25)
  WaitTime(0.5)
  OnGameFlag(4001)
  OnGameFlag(4000)
  Fadein(true, false, 60)
  WaitTime(0.5)
  PlayBgm(4)
  SetFieldBgmNo(4)
  WaitFade()
  WaitTime(1)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  local1.cnt = 10
  while local1.cnt > 0 do
    local1.x = local1.x - 0.002
    local1.z = local1.z - 0.002
    SetUnitPos(0, local1.x, 0.0078, local1.z)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  ShakeCamera(5, 0.2)
  PlaySe(55)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  local1.cnt = 10
  while local1.cnt > 0 do
    local1.x = local1.x + 0.002
    local1.z = local1.z + 0.002
    SetUnitPos(0, local1.x, 0.0078, local1.z)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  local1.cnt = 10
  local1.x, local1.y, local1.z = GetUnitPos(0)
  while local1.cnt > 0 do
    local1.x = local1.x - 0.002
    local1.z = local1.z - 0.002
    SetUnitPos(0, local1.x, 0.0078, local1.z)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  ShakeCamera(5, 0.2)
  PlaySe(55)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  local1.cnt = 10
  while local1.cnt > 0 do
    local1.x = local1.x + 0.002
    local1.z = local1.z + 0.002
    SetUnitPos(0, local1.x, 0.0078, local1.z)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  WaitTime(0.5)
  SetMes(0)
  WaitTime(0.5)
  SetUnitMotion(local1.LICIRU, 9)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  WaitTime(0.5)
  SetMes(1)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  WaitTime(0.5)
  SetUnitMotion(local1.LICIRU, 1)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  WaitTime(0.5)
  StartAutoEmotion(local1.LICIRU, 1, 1)
  PlaySe(54)
  WaitTime(1)
  SetMes(2)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  SetMes(7)
  WaitTime(0.5)
  StartAutoEmotion(local1.LICIRU, 0, 1)
  PlaySe(41)
  WaitTime(0.5)
  SetMes(8)
  WaitTime(0.5)
  SetMes(9)
  WaitTime(0.5)
  StartAutoEmotion(0, 5, 1)
  PlaySe(55)
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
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
  Fadeout(true, false, 0, 60)
  WaitFade()
  WaitTime(1)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(0.5)
  SetMes(16)
  WaitTime(0.5)
  SetMes(17)
  WaitTime(0.5)
  SetMes(18)
  WaitTime(0.5)
  SetMes(19)
  WaitTime(0.5)
  SetMes(20)
  WaitTime(0.5)
  SetEventMoveSpeedRate(local1.LICIRU, 0.4)
  MoveUnit(local1.LICIRU, -0.2, 0, -0.2, true)
  MoveCamera(60, -0.3, 0, -0.3, true)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(21)
  WaitTime(0.5)
  SetMes(22)
  WaitTime(0.5)
  SetMes(23)
  WaitTime(0.5)
  SetMes(24)
  WaitTime(0.5)
  SetMes(25)
  WaitTime(0.5)
  local3, local4, local5 = GetUnitPos(0)
  MoveCamera(20, 0.2, 0, 0.2, true)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(26)
  WaitTime(0.5)
  SetUnitDir(local1.LICIRU, 1)
  StartAutoEmotion(local1.LICIRU, 1, 1)
  PlaySe(54)
  WaitTime(0.5)
  SetMes(27)
  WaitTime(0.5)
  SetEventMoveSpeedRate(0, 0.5)
  MoveUnit(0, -0.2, 0, -0.2, true)
  MoveCamera(30, -0.2, 0, -0.2, true)
  WaitMoveUnit(0)
  WaitTime(0.5)
  SetMes(28)
  WaitTime(0.5)
  local3, local4, local5 = GetMidpoint(0, local1.HEROINE)
  MoveCamera(30, local3, local4, local5 + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(29)
  WaitTime(0.5)
  SetUnitDir(0, 1)
  WaitTime(0.5)
  SetMes(30)
  WaitTime(0.5)
  SetUnitDir(local1.LICIRU, 1)
  WaitTime(0.5)
  SetMes(31)
  WaitTime(0.5)
  MoveCamera(30, -0.2, 0, -0.2, true)
  WaitMoveCamera()
  WaitTime(0.2)
  StartAutoEmotion(local1.LICIRU, 2, 1)
  WaitTime(0.3)
  SetMes(32)
  WaitTime(0.5)
  AddGuildFame(50)
  Fadeout(true, false, 0, 60)
  WaitFade()
  GuildPartyIn(4)
  ClearTalkInfo()
  DispExtraCharacter(true)
  HideParty(1, false)
  HideParty(2, false)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  UnloadUnit(local1.LICIRU)
  UnloadUnit(local1.HEROINE)
  SetUnitMotion(0, 1)
  SetUnitFixMotionFlag(0, false)
  PlayBgm(4)
  OffGameFlag(4004)
  OffGameFlag(4001)
  OffGameFlag(4000)
  OffGameFlag(4006)
  OffGameFlag(4007)
  OnGameFlag(827)
  SetMainQuestID(41)
  UnloadMesData()
  Fadein(true, true, 60)
  WaitFade()
end
