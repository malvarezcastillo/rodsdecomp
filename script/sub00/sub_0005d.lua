DeleteAllEnemy()
do
  local local1 = {}
  LoadMesData("s0005d.msg")

  local function MoveCameraToUnit(unit, duration) -- lines 1019-1023
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1027-1039
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1043-1049
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  local function PlacePartyNearHero() -- lines 1057-1119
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

  DispExtraCharacter(false)
  local1.OYAKATA = LoadUnit(21, 94, 0)
  local1.RUCIFY = LoadUnit(2, 1, 0)
  local1.HEROINE = LoadUnit(20, 66, 0)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  local1.x, local1.y, local1.z = 7.5, 0.0078, 9.3
  SetUnitPos(0, local1.x + 0.9, local1.y, local1.z + 0.45)
  SetUnitPos(local1.RUCIFY, local1.x - 0.3 + 0.7, local1.y, local1.z - 0.3 + 0.35)
  SetUnitPos(local1.HEROINE, local1.x + 0.2 + 0.85, local1.y, local1.z - 0.15 + 0.4)
  SetUnitPos(local1.OYAKATA, local1.x - 1, local1.y, local1.z + 0.3)
  SetUnitDir(0, 3)
  SetUnitDir(local1.RUCIFY, 3)
  SetUnitDir(local1.HEROINE, 3)
  SetUnitDir(local1.OYAKATA, 1)
  OnGameFlag(4000)
  HideParty(1, true)
  HideParty(2, true)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  EventCameraMode()
  SetCameraPos(local1.x - 0.1, local1.y, local1.z + -0.25 - 0.1)
  SetEventMoveSpeedRate(0, 0.5)
  SetEventMoveSpeedRate(local1.HEROINE, 0.5)
  SetEventMoveSpeedRate(local1.RUCIFY, 0.5)
  MoveUnit(0, local1.x, local1.y, local1.z)
  MoveUnit(local1.RUCIFY, local1.x - 0.3, local1.y, local1.z - 0.3)
  MoveUnit(local1.HEROINE, local1.x + 0.15, local1.y, local1.z - 0.2)
  Fadein(true, false, 60)
  WaitFade()
  SetMesAsync(0)
  WaitMoveUnit(local1.RUCIFY)
  SetUnitDir(local1.RUCIFY, 1)
  WaitMes()
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  WaitTime(0.5)
  SetUnitDir(0, 0)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  MoveCamera(20, local1.x - 0.3, 0.0078, 9.429443)
  WaitMoveCamera()
  StartEmotion(0, 0, 96, true)
  WaitTime(1)
  EndEmotion(0)
  SetUnitDir(local1.HEROINE, 0)
  WaitTime(0.5)
  SetEventMoveSpeedRate(local1.OYAKATA, 0.6)
  StartEmotion(local1.OYAKATA, 22)
  MoveUnit(local1.OYAKATA, 3.5, 0, 0.4, true)
  local1.cnt = 0
  while local1.cnt == 0 do
    local1.a, local1.b, local1.c = GetUnitPos(local1.OYAKATA)
    local1.aa, local1.b, local1.c = GetCameraPos()
    if local1.a >= local1.aa then
      local1.a, local1.b, local1.c = GetUnitPos(local1.OYAKATA)
      DPRINT(local1.c)
      CharCameraMode(local1.OYAKATA)
      local1.cnt = 1
    end
    Pass()
  end
  SetUnitDir(0, 5)
  WaitTime(0.5)
  SetUnitDir(0, 1)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  SetCameraToUnit(local1.OYAKATA)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  EndEmotion(local1.OYAKATA)
  SetUnitDir(0, 1)
  SetUnitDir(local1.RUCIFY, 1)
  StartEmotion(0, 10)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  MoveCamera(80, local1.x + 0, local1.y, local1.z + -0.25 + 0)
  WaitMoveCamera()
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  EndEmotion(0)
  MoveCameraBetween(0, local1.RUCIFY, 30)
  WaitMoveCamera()
  SetUnitDir(0, 3)
  StartEmotion(0, 15)
  WaitTime(0.5)
  WaitTime(0.5)
  EndEmotion(0)
  SetMes(3)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  OnGameFlag(1900)
  UnloadUnit(local1.OYAKATA)
  UnloadUnit(local1.RUCIFY)
  UnloadUnit(local1.HEROINE)
  DispExtraCharacter(true)
  ClearTalkInfo()
  UnloadMesData()
  OffGameFlag(4000)
  HideParty(1, false)
  HideParty(2, false)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  CharCameraMode(0)
  PlacePartyNearHero()
  Fadein(true, true, 60)
  WaitFade()
  OffGameFlag(4000)
  OffGameFlag(4001)
end
