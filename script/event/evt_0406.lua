do
  local local1 = {}

  local function PlacePartyNearHero() -- lines 999-1061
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

  OnGameFlag(4001)
  OnGameFlag(4003)
  Fadeout(true, true, 0, 60)
  WaitFrame(30)
  DeleteAllEnemy()
  WaitFade()
  local1.camera = GetCameraDist()
  ChangeCameraDist(160)
  OnGameFlag(4000)
  HideParty(1, true)
  HideParty(2, true)
  LoadMesData("d0406.msg")
  EventCameraMode()
  ChangeMap(10, 3, 0)
  SetCameraPos(-10, 0, 0)
  Fadein(true, false, 60)
  MoveCamera(180, -8.1, 0, 5)
  WaitTime(2)
  Fadeout(true, false, 0, 60)
  WaitFade()
  ChangeMap(10, 3, 0)
  SetCameraPos(-10, 0, -5)
  Fadein(true, false, 60)
  MoveCamera(200, -8.1, 0, -5)
  WaitTime(2)
  Fadeout(true, false, 0, 60)
  WaitFade()
  ChangeMap(10, 1, 0)
  SetCameraPos(1.7, 0, -12.8)
  Fadein(true, false, 60)
  MoveCamera(180, 4, 0, -12.4)
  WaitTime(2)
  Fadeout(true, false, 0, 60)
  WaitFade()
  OffGameFlag(4003)
  ChangeMap(10, 2, 0)
  local1.VISERUK = LoadUnit(3, 5)
  local1.HEROINE = LoadUnit(1, 19)
  SetUnitPos(local1.VISERUK, 13.9, 0.0078, -14.5)
  SetUnitPos(0, 14.4, 0.0078, -14.2)
  SetUnitPos(local1.HEROINE, 14.1, 0.0078, -14)
  SetUnitDir(0, 3)
  SetUnitDir(local1.HEROINE, 3)
  SetUnitDir(local1.VISERUK, 0)
  RegistTalkInfoL("ヴィセルク ", "Viselc　", "Viselc　", local1.VISERUK)
  SetUnitDir(local1.VISERUK, 1)
  EventCameraMode()
  SetCameraPos(14.2, 0.0078, -17.6)
  WaitTime(0.5)
  ChangeCameraDist(120)
  MoveCamera(240, 14.2, 0.0078, -14.6)
  Fadein(true, false, 60)
  WaitFade()
  Set2DEffect(true, 1)
  WaitTime(3.5)
  Set2DEffect(true, 4)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(0)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  StartAutoEmotion(local1.VISERUK, 8, 1)
  PlaySe(41)
  WaitTime(1.5)
  MoveUnit(local1.VISERUK, -0.2, 0, 2, true)
  MoveCamera(90, -0.1, 0, 0.5, true)
  WaitTime(0.5)
  MoveUnit(0, -0.2, 0, 1.5, true)
  MoveUnit(local1.HEROINE, -0.1, 0, 2, true)
  Fadeout(true, false, 0, 60)
  StopBgm(60)
  WaitFade()
  PlayBgm(5)
  SetFieldBgmNo(5)
  UnloadMesData()
  OffGameFlag(4000)
  UnloadUnit(local1.HEROINE)
  UnloadUnit(local1.VISERUK)
  CharCameraMode(0)
  ChangeCameraDist(local1.camera)
  HideParty(1, false)
  HideParty(2, false)
  local1.dir = GetUnitDir(0)
  PartyIn(0, 0)
  SetUnitDir(0, local1.dir)
  PlacePartyNearHero()
  OnGameFlag(12)
  OffGameFlag(4001)
  Fadein(true, true, 60)
  WaitFade()
end
