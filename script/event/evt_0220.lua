Fadeout(false, true, 0, 30)
WaitFade()
do
  local local1 = {}
  local1.x, local1.y, local1.z = 0

  local function PlacePartyNearHero() -- lines 1007-1043
    Pass()
    local1.PT1 = GetChrType(1)
    local1.PT2 = GetChrType(2)
    local1.x, local1.y, local1.z = GetUnitPos(0)
    local1.dir = GetUnitDir(0)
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
      SetUnitDir(1, GetUnitDir(0))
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
      SetUnitDir(2, GetUnitDir(0))
    end
  end

  HideParty(1, true)
  HideParty(2, true)
  OnGameFlag(4000)
  OnGameFlag(4001)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  WaitCameraDist()
  LoadMesData("d0220.msg")
  local1.HEROINE = LoadUnit(20, 66)
  local1.rusifi = LoadUnit(2, 1)
  local1.colm = LoadUnit(20, 54)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.rusifi)
  SetUnitPos(0, -3.9, 0.0078, 8.5)
  SetUnitPos(local1.HEROINE, -4.1, 0.0078, 8.7)
  SetUnitPos(local1.rusifi, -3.65, 0.0078, 8.9)
  SetUnitPos(local1.colm, -5, 0.0078, 2)
  EventCameraMode()
  local1.x, local1.y, local1.z = GetUnitPos(local1.colm)
  SetCameraPos(local1.x + 0.1, local1.y, local1.z + 0.2 + -0.25)
  SetUnitDir(0, 3)
  SetUnitDir(local1.HEROINE, 3)
  SetUnitDir(local1.rusifi, 3)
  SetUnitDir(local1.colm, 3)
  SetEventMoveSpeedRate(0, 1)
  SetEventMoveSpeedRate(local1.HEROINE, 0.4)
  SetEventMoveSpeedRate(local1.rusifi, 0.6)
  SetEventMoveSpeedRate(local1.colm, 0.6)
  Fadein(true, false, 30)
  MoveUnit(local1.colm, -0.05, 0, -0.25, true)
  WaitMoveUnit(local1.colm)
  WaitTime(0.7)
  SetUnitDir(local1.colm, 2)
  WaitTime(0.7)
  SetUnitDir(local1.colm, 3)
  WaitTime(0.7)
  SetUnitDir(local1.colm, 2)
  WaitTime(0.7)
  SetUnitDir(local1.colm, 3)
  WaitTime(1)
  MoveUnit(local1.colm, -0.4, 0, -1.2, true)
  WaitTime(1.5)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  MoveCamera(60, local1.x - 0.05, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  MoveUnit(0, -0.05, 0, -0.3, true)
  StartAutoEmotion(0, 0, 0.7)
  WaitTime(1.2)
  SetMes(0)
  WaitTime(0.5)
  MoveUnit(local1.rusifi, -0.05, 0, -0.3, true)
  WaitTime(0.1)
  MoveUnit(local1.HEROINE, -0.05, 0, -0.3, true)
  WaitMoveUnit(local1.HEROINE)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  MoveUnit(0, -0.05, 0, -0.2, true)
  MoveCamera(11, -0.05, 0, -0.15, true)
  WaitMoveCamera()
  WaitMoveUnit(0)
  WaitTime(0.5)
  SetUnitDir(0, 1)
  WaitTime(0.2)
  SetUnitDir(local1.HEROINE, 2)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  SetUnitMotion(local1.HEROINE, 6)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  SetMes(3)
  WaitTime(0.5)
  SetEventMoveSpeedRate(0, 1)
  SetEventMoveSpeedRate(local1.HEROINE, 1)
  SetEventMoveSpeedRate(local1.rusifi, 1)
  MoveCamera(72, -0.6, 0, -1.8, true)
  MoveUnit(0, -0.4, 0, -1.2, true)
  WaitTime(0.1)
  MoveUnit(local1.HEROINE, -0.4, 0, -1.2, true)
  WaitTime(0.1)
  MoveUnit(local1.rusifi, -0.4, 0, -1.2, true)
  WaitTime(0.5)
  Fadeout(true, false, 0, 30)
  WaitFade()
  UnloadMesData()
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  PartyIn(0, 0)
  CharCameraMode(0)
  OffGameFlag(4000)
  OffGameFlag(4001)
  OnGameFlag(36)
  HideParty(1, false)
  HideParty(2, false)
  PlacePartyNearHero()
  UnloadUnit(local1.HEROINE)
  UnloadUnit(local1.rusifi)
  UnloadUnit(local1.colm)
  Fadein(true, true, 30)
  WaitFade()
end
