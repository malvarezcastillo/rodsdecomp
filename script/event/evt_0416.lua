do
  local local1 = {}

  local function PlacePartyNearHero() -- lines 997-1053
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

  local function GetMidpoint(unit1, unit2) -- lines 1057-1069
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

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

  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  DispExtraCharacter(false)
  DeleteAllEnemy()
  ChangeMap(29, 0, 0)
  LoadMesData("d0416.msg")
  HideParty(1, true)
  HideParty(2, true)
  OnGameFlag(4000)
  local1.HEROINE = LoadUnit(20, 66)
  local1.LICIRU = LoadUnit(4, 19)
  SetEventMoveSpeedRate(0, 0.8)
  SetEventMoveSpeedRate(local1.HEROINE, 0.8)
  SetEventMoveSpeedRate(local1.LICIRU, 0.8)
  SetUnitPos(0, -15.8, 0.0078, -17.5)
  SetUnitPos(local1.HEROINE, -15.6, 0.0078, -17.5)
  SetUnitPos(local1.LICIRU, -15.8, 0.0078, -15.5)
  SetUnitDir(0, 0)
  SetUnitDir(local1.HEROINE, 0)
  SetUnitDir(local1.LICIRU, 0)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  EventCameraMode()
  SetCameraPos(-13.8, 0.0078, -14)
  CharCameraMode(local1.LICIRU)
  Fadein(true, false, 120)
  MoveUnit(local1.LICIRU, -13.7, 0.0078, -14.05)
  WaitMoveUnit(local1.LICIRU)
  local1.x, local1.y, local1.z = GetUnitPos(local1.LICIRU)
  EventCameraMode()
  SetCameraPos(local1.x, local1.y, local1.z + -0.25)
  WaitTime(0.5)
  StartEmotion(local1.LICIRU, 23)
  PlaySe(53)
  WaitTime(0.5)
  SetMes(0)
  SetUnitPos(0, -15.8, 0.0078, -15.5)
  SetUnitPos(local1.HEROINE, -15.8, 0.0078, -16)
  MoveUnit(local1.HEROINE, -14.1, 0.0078, -13.55)
  MoveUnit(0, -14.05, 0.0078, -14.25)
  WaitMoveUnit(0)
  WaitMoveUnit(local1.HEROINE)
  WaitTime(0.2)
  SetUnitDir(local1.HEROINE, 2)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.LICIRU)
  SetCameraPos(local1.x, local1.y, local1.z + -0.25)
  local1.x, local1.y, local1.z = GetMidpoint(0, local1.LICIRU)
  MoveCamera(20, local1.x, local1.y, local1.z + -0.25)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  StartEmotion(0, 10)
  WaitTime(1.5)
  EndEmotion(0)
  WaitTime(0.5)
  MoveUnit(0, 0.1, 0, 0.1, true)
  WaitMoveUnit(0)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  EndEmotion(local1.LICIRU)
  local1.x, local1.y, local1.z = GetUnitPos(local1.LICIRU)
  MoveCamera(20, local1.x, local1.y, local1.z + -0.25)
  WaitTime(0.5)
  StartAutoEmotion(local1.LICIRU, 1, 1)
  PlaySe(54)
  WaitTime(0.5)
  WaitTime(0.5)
  SetUnitDir(local1.LICIRU, 3)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  StartEmotion(0, 5)
  PlaySe(55)
  WaitTime(1)
  EndEmotion(0)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  StartAutoEmotion(local1.LICIRU, 2, 1)
  WaitTime(0.5)
  SetMes(6)
  SetEventMoveSpeedRate(local1.LICIRU, 0.8)
  SetEventMoveSpeedRate(0, 0.5)
  SetEventMoveSpeedRate(local1.HEROINE, 0.5)
  WaitTime(0.5)
  SetUnitDir(local1.LICIRU, 1)
  WaitTime(0.5)
  StartEmotion(local1.LICIRU, 23)
  PlaySe(53)
  WaitTime(1)
  MoveUnit(local1.LICIRU, -12.8, 0.0078, -13.25)
  WaitMoveUnit(local1.LICIRU)
  SetUnitDir(local1.HEROINE, 1)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  MoveCamera(20, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  StartAutoEmotion(0, 5, 1)
  PlaySe(55)
  WaitTime(0.5)
  SetMes(7)
  WaitTime(0.5)
  MoveUnit(0, -12.8, 0.0078, -13.05)
  WaitTime(1)
  MoveUnit(local1.HEROINE, -12.8, 0.0078, -12.75)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.LICIRU)
  UnloadUnit(local1.HEROINE)
  HideParty(1, false)
  HideParty(2, false)
  UnloadMesData()
  OffGameFlag(4000)
  local1.dir = GetUnitDir(0)
  PartyIn(0, 0)
  SetUnitDir(0, local1.dir)
  PlacePartyNearHero()
  CharCameraMode(0)
  ChangeCameraDist(local1.camera)
  OnGameFlag(15)
  DispExtraCharacter(true)
  Fadein(true, true, 60)
  WaitFade()
end
