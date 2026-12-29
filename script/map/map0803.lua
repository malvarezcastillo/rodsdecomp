local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -7.15
MapInfo.Camera.Z0 = 0
MapInfo.Camera.X1 = 8.15
MapInfo.Camera.Z1 = 9
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -7.2,
  Y0 = -2,
  Z0 = 0,
  X1 = -7.4,
  Y1 = 2,
  Z1 = 9,
  Action = 0,
  MapType = 8,
  MapNo = 1,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 8.2,
  Y0 = -2,
  Z0 = 0,
  X1 = 8.4,
  Y1 = 2,
  Z1 = 9,
  Action = 0,
  MapType = 8,
  MapNo = 5,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 0.2,
  Z = 4
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 3,
  Y = 1,
  Z = 3
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 5,
  Y = 1,
  Z = 5
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -1.5679,
  Y = 0.0078,
  Z = 2.804
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -1.5679,
  Y = 0.0078,
  Z = 5.3848
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 2.9438,
  Y = 0.0078,
  Z = 2.804
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 2.9438,
  Y = 0.0078,
  Z = 5.3848
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -5.1057,
  Y = 0.0078,
  Z = 2.8469
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 59}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 28}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 3
if CheckGameFlag(436) == true and CheckGameFlag(438) == false then
  RegistFieldStartScript("/script/sub04/sub_0110g.lbn")
end
if CheckGameFlag(1949) == true then
  SetFieldBgmNo(14)
else
  SetFieldBgmNo(5)
end
