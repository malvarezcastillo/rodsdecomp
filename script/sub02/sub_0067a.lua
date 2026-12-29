if CheckGameFlag(1424) == true then
  ChangeScript("/script/sub02/sub_0067c.lbn")
  return
elseif CheckGameFlag(1420) == true then
  ChangeScript("/script/sub02/sub_0067d.lbn")
  return
elseif GetGameProgress() >= 600 and CheckGameFlag(1420) == false then
  ChangeScript("/script/sub02/sub_0067e.lbn")
  return
end
