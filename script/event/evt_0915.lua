Fadeout(true, true, 0, 60)
WaitFade()
DeleteAllEnemy()
DispExtraCharacter(false)
do
  local local1 = {}

  local function MoveCameraToUnit(unit, duration) -- lines 1009-1013
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1017-1029
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function JumpUnit(unit, height) -- lines 1033-1055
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

  local function PlacePartyNearHero() -- lines 1061-1123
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

  OnGameFlag(4000)
  OnGameFlag(4001)
  local1.camera = GetCameraDist()
  HideParty(1, true)
  HideParty(2, true)
  ChangeCameraDist(130, 1)
  LoadMesData("d0915.msg")
  local1.rusifi = LoadUnit(2, 1, 0)
  local1.LICIRU = LoadUnit(4, 19, 0)
  SetUnitPos(0, -7, 0.1428, -9.5)
  SetUnitPos(local1.rusifi, -6.6, 0.1428, -9.25)
  SetUnitPos(local1.LICIRU, -6.4, 0.0078, -9.8)
  SetUnitDir(0, 3)
  SetUnitDir(local1.rusifi, 3)
  SetUnitDir(local1.LICIRU, 0)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.rusifi)
  EventCameraMode()
  SetCameraPos(-7.4, 0.0078, -10.2)
  SetEventMoveSpeedRate(0, 0.5)
  SetEventMoveSpeedRate(local1.rusifi, 0.8)
  SetEventMoveSpeedRate(local1.LICIRU, 0.5)
  StartEmotion(0, 10)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  EndEmotion(0)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(0)
  WaitTime(0.5)
  MoveCameraBetween(local1.rusifi, 0, 60)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  SetUnitDir(0, 1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  WaitTime(0.5)
  MoveCameraToUnit(local1.LICIRU, 45)
  WaitMoveCamera()
  WaitTime(0.5)
  WaitTime(0.5)
  MoveUnit(local1.LICIRU, -7.45, 0.0078, -10.2)
  WaitTime(0.5)
  MoveCamera(45, -7.45, 0.0078, -10.45)
  WaitMoveUnit(local1.LICIRU)
  WaitTime(0.5)
  SetUnitDir(0, 3)
  WaitTime(0.5)
  JumpUnit(local1.LICIRU, 0.5)
  PlaySe(85)
  JumpUnit(local1.LICIRU, 0.5)
  PlaySe(85)
  WaitTime(0.5)
  WaitTime(0.5)
  StartEmotion(local1.LICIRU, 1)
  PlaySe(54)
  SetUnitDir(local1.LICIRU, 1)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  EndEmotion(local1.LICIRU)
  WaitTime(0.5)
  MoveCameraToUnit(0, 80)
  WaitMoveCamera()
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  SetUnitDir(0, 1)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  MoveCameraToUnit(local1.LICIRU, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(7)
  WaitTime(0.5)
  SetUnitDir(0, 3)
  WaitTime(0.5)
  WaitTime(0.5)
  MoveCameraToUnit(0, 90)
  WaitTime(0.5)
  StartEmotion(0, 10)
  StartEmotion(local1.rusifi, 10)
  StartEmotion(local1.LICIRU, 10)
  PlaySe(55)
  WaitTime(1.5)
  EndEmotion(0)
  EndEmotion(local1.rusifi)
  EndEmotion(local1.LICIRU)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(8)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.rusifi)
  UnloadUnit(local1.LICIRU)
  HideParty(1, false)
  HideParty(2, false)
  PlacePartyNearHero()
  ClearTalkInfo()
  UnloadMesData()
  OnGameFlag(56)
  CharCameraMode(0)
  ChangeCameraDist(local1.camera, 1)
  WaitFrame(1)
  DispExtraCharacter(true)
  Fadein(true, true, 60)
  WaitFade()
  OffGameFlag(4000)
  OffGameFlag(4001)
end
