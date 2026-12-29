Fadeout(false, true, 0, 60)
WaitFade()
OnGameFlag(4000)
OnGameFlag(4001)
DeleteAllEnemy()
HideParty(1, true)
HideParty(2, true)
do
  local local1 = {}
  local local2, local3, local4

  local function MoveCameraToUnit(unit, duration) -- lines 1021-1025
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1029-1041
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function PlacePartyNearHero() -- lines 1049-1111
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

  StopBgm(120)
  WaitFrame(150)
  PlayBgm(13)
  LoadMesData("s0005h.msg")
  DispExtraCharacter(false)
  local1.RUCIFY = LoadUnit(2, 1, 0)
  local1.HEROINE = LoadUnit(20, 66, 0)
  local1.OYAKATA = LoadUnit(21, 94)
  SetUnitMotion(local1.OYAKATA, 9)
  SetUnitFixMotionFlag(local1.OYAKATA, false)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("親方", "Boss　", "Boss　", local1.OYAKATA, 80)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  SetUnitDir(0, 2)
  SetUnitDir(local1.RUCIFY, 2)
  SetUnitDir(local1.HEROINE, 2)
  SetUnitDir(local1.OYAKATA, 3)
  local1.x, local1.y, local1.z = -8.4, 0.0078, -9.1
  SetUnitPos(local1.OYAKATA, local1.x, local1.y, local1.z)
  SetCameraPos(local1.x, local1.y, local1.z + -0.25 - 0)
  SetUnitPos(0, local1.x - 0.4, local1.y, local1.z + 0.4)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  SetUnitPos(local1.RUCIFY, local1.x - 0.25, local1.y, local1.z - 0.1)
  SetUnitPos(local1.HEROINE, local1.x + 0.1, local1.y, local1.z + 0.3)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  EventCameraMode()
  SetEventMoveSpeedRate(local1.OYAKATA, 0.6)
  StartEmotion(local1.OYAKATA, 22, 70)
  StartEmotion(0, 10)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(0)
  WaitTime(0.5)
  WaitTime(0.5)
  MoveCameraBetween(0, local1.OYAKATA, 60)
  WaitMoveCamera()
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(17)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  EndEmotion(local1.OYAKATA)
  SetUnitDir(local1.OYAKATA, 0)
  WaitTime(0.5)
  StartAutoEmotion(local1.OYAKATA, 0, 1, 70, true)
  WaitTime(0.5)
  EndEmotion(0)
  SetMes(1)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  RegistTalkInfoL("親方", "Boss　", "Boss　", local1.OYAKATA)
  SetMesAsync(3)
  SetUnitMotion(local1.OYAKATA, 7)
  SetUnitFixMotionFlag(local1.OYAKATA, false)
  WaitMes()
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  Fadeout(true, false, 1, 1)
  WaitFade()
  PlaySe(105)
  ChangeCameraDist(110, 1)
  MoveCameraToUnit(local1.OYAKATA, 1)
  ShakeCamera(30, 0.5)
  Fadein(true, false, 10)
  SetMes(5)
  WaitTime(0.5)
  ChangeCameraDist(130, 30)
  MoveCameraBetween(0, local1.OYAKATA, 30)
  WaitMoveCamera()
  WaitTime(0.1)
  SetMes(6)
  WaitTime(0.5)
  Fadeout(true, false, 1, 1)
  WaitFade()
  PlaySe(105)
  ChangeCameraDist(110, 1)
  MoveCameraToUnit(local1.OYAKATA, 1)
  ShakeCamera(30, 0.5)
  Fadein(true, false, 10)
  SetMes(7)
  WaitTime(0.5)
  ChangeCameraDist(130, 45)
  MoveCameraBetween(0, local1.OYAKATA, 45)
  WaitMoveCamera()
  StartEmotion(0, 5)
  PlaySe(55)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(8)
  WaitTime(0.5)
  StartEmotion(local1.OYAKATA, 22)
  SetMes(9)
  WaitTime(0.5)
  EndEmotion(local1.OYAKATA)
  EndEmotion(0)
  MoveCameraToUnit(local1.OYAKATA, 20)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  MoveCameraToUnit(0, 15)
  StartAutoEmotion(0, 0, 1, 96, true)
  SetMes(11)
  WaitTime(0.5)
  MoveCameraBetween(0, local1.OYAKATA, 60)
  StartEmotion(local1.OYAKATA, 22)
  SetMes(12)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(13)
  WaitTime(0.5)
  EndEmotion(local1.OYAKATA)
  SetMes(14)
  WaitTime(0.5)
  MoveCamera(45, -0.2, 0, 0.7, true)
  SetEventMoveSpeedRate(local1.OYAKATA, 0.7)
  MoveUnit(local1.OYAKATA, -0.2, 0, 1.3, true)
  WaitTime(0.7)
  SetUnitDir(0, 1)
  SetUnitDir(local1.RUCIFY, 1)
  WaitTime(0.3)
  SetUnitDir(local1.HEROINE, 1)
  WaitMoveUnit(local1.OYAKATA)
  SetUnitDir(local1.OYAKATA, 3)
  WaitTime(0.5)
  StartEmotion(local1.OYAKATA, 22)
  SetMes(15)
  WaitTime(0.5)
  MoveUnit(local1.OYAKATA, -0.3, 0, 1.3, true)
  WaitTime(0.7)
  SetUnitDir(0, 5)
  SetUnitDir(local1.HEROINE, 0)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  MoveCameraToUnit(0, 60)
  WaitMoveCamera()
  StartEmotion(local1.RUCIFY, 22)
  WaitTime(0.5)
  SetMes(16)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(17)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  EndEmotion(local1.RUCIFY)
  EndEmotion(local1.OYAKATA)
  OnGameFlag(1903)
  SetMainQuestID(13)
  AddGuildFame(50)
  UnloadUnit(local1.OYAKATA)
  UnloadUnit(local1.HEROINE)
  UnloadUnit(local1.RUCIFY)
  DispExtraCharacter(true)
  ClearTalkInfo()
  UnloadMesData()
  StopBgm(120)
  WaitFrame(150)
  PlayBgm(5)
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
