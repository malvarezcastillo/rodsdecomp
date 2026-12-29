Fadeout(true, true, 0, 60)
WaitFade()
DeleteAllEnemy()
do
  local local1 = {}

  local function MoveCameraToUnit(unit, duration) -- lines 1013-1017
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1021-1033
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1037-1043
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  local function PlacePartyNearHero() -- lines 1051-1113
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
  LoadMesData("s0005e.msg")
  local1.x, local1.y, local1.z = GetUnitPos(SearchUnitID(20, 28))
  DispExtraCharacter(false)
  local1.DAIKU = SearchUnitID(20, 28)
  local1.RUCIFY = LoadUnit(2, 1)
  local1.HEROINE = LoadUnit(20, 66)
  SetUnitDisp(local1.DAIKU, true)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  RegistTalkInfoL("大工", "Carpenter　", "Carpenter　", local1.DAIKU)
  SetUnitPos(0, local1.x + 0.3, local1.y, local1.z - 0.6)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  SetUnitPos(local1.RUCIFY, local1.x - 0.2, local1.y, local1.z + 0)
  SetUnitPos(local1.HEROINE, local1.x + 0.15, local1.y, local1.z + 0.2)
  SetUnitDir(0, 0)
  SetUnitDir(local1.RUCIFY, 0)
  SetUnitDir(local1.HEROINE, 0)
  SetUnitDir(local1.DAIKU, 2)
  HideParty(1, true)
  HideParty(2, true)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  EventCameraMode()
  SetCameraPos(-3, 0.0078, 11.6)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  MoveCameraBetween(0, local1.DAIKU, 100)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(0)
  WaitTime(0.5)
  MoveCameraBetween(local1.RUCIFY, local1.HEROINE, 8)
  StartEmotion(0, 0, 96, true)
  StartEmotion(local1.RUCIFY, 0, 96, true)
  SetMes(1)
  WaitTime(0.5)
  EndEmotion(0)
  EndEmotion(local1.RUCIFY)
  MoveCameraBetween(0, local1.DAIKU, 30)
  WaitMoveCamera()
  WaitTime(0.1)
  SetMes(2)
  WaitTime(0.5)
  MoveCameraToUnit(local1.RUCIFY, 20)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  StartEmotion(local1.DAIKU, 5)
  PlaySe(55)
  MoveCameraBetween(local1.RUCIFY, local1.DAIKU, 45)
  WaitMoveCamera()
  WaitTime(0.7)
  SetUnitDir(local1.DAIKU, 1)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  EndEmotion(local1.DAIKU)
  WaitTime(0.5)
  SetUnitDir(local1.DAIKU, 2)
  StartEmotion(local1.DAIKU, 15)
  WaitTime(0.5)
  SetMes(7)
  WaitTime(0.5)
  WaitTime(0.5)
  StartEmotion(0, 10)
  MoveCameraBetween(0, local1.RUCIFY, 60)
  WaitMoveCamera()
  WaitTime(0.5)
  EndEmotion(0)
  WaitTime(0.5)
  WaitTime(0.5)
  EndEmotion(local1.DAIKU)
  SetMes(8)
  WaitTime(0.5)
  SetUnitDir(local1.HEROINE, 3)
  SetUnitDir(local1.RUCIFY, 1)
  WaitTime(0.5)
  SetMes(9)
  WaitTime(0.5)
  WaitTime(0.5)
  StartAutoEmotion(local1.RUCIFY, 0, 1, 96, true)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  MoveCameraBetween(0, local1.DAIKU, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  StartEmotion(local1.DAIKU, 1)
  PlaySe(54)
  WaitTime(1)
  EndEmotion(local1.DAIKU)
  SetUnitDir(local1.RUCIFY, 0)
  SetUnitDir(local1.HEROINE, 0)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(11)
  WaitTime(0.5)
  StartAutoEmotion(local1.DAIKU, 0, 1, 96, true)
  WaitTime(0.5)
  SetMes(12)
  WaitTime(0.5)
  WaitTime(0.5)
  SetUnitDir(0, 7)
  SetUnitDir(local1.RUCIFY, 1)
  SetUnitDir(local1.HEROINE, 3)
  MoveCameraBetween(0, local1.RUCIFY, 45)
  WaitMoveCamera()
  WaitTime(0.5)
  StartEmotion(0, 5)
  PlaySe(55)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(13)
  WaitTime(0.5)
  SetMes(14)
  WaitTime(0.5)
  EndEmotion(0)
  SetMes(15)
  WaitTime(0.5)
  SetMes(16)
  WaitTime(0.5)
  MoveCameraBetween(0, local1.DAIKU, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(17)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  OnGameFlag(1901)
  SetMainQuestID(11)
  UnloadUnit(local1.RUCIFY)
  UnloadUnit(local1.HEROINE)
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
