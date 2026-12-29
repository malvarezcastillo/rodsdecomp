if GetJob(0) == 6 then
  ChangeScript("/script/guild/gld_jobchg_bls.lbn")
  return
elseif GetJob(0) == 13 then
  ChangeScript("/script/guild/gld_limit_bls.lbn")
  return
else
  ChangeScript("/script/guild/gld_jobchg_mer.lbn")
  return
end
